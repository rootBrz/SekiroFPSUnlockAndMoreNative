#include "controller.h"
#include "MinHook.h"
#include "offset.h"
#include "utils.h"

#include <cfgmgr32.h>
#include <cwchar>
#include <cwctype>
#include <string_view>
#include <vector>

namespace
{
using ParseAtlasFn = void (*)(void *, const char *, size_t);
ParseAtlasFn originalParseAtlas;

bool IsPlayStationProduct(DWORD product)
{
  switch (product)
  {
  case 0x0268: // DualShock 3
  case 0x05c4: // DualShock 4
  case 0x09cc: // DualShock 4 v2
  case 0x0ba0: // DualShock 4 wireless adapter
  case 0x0ce6: // DualSense
  case 0x0df2: // DualSense Edge
    return true;
  default:
    return false;
  }
}

bool HasPlayStationRawInput()
{
  // The number of devices can change between the two Raw Input calls.
  for (int attempt = 0; attempt < 2; ++attempt)
  {
    UINT count = 0;
    if (GetRawInputDeviceList(nullptr, &count, sizeof(RAWINPUTDEVICELIST)) != 0 || count == 0)
      return false;
    std::vector<RAWINPUTDEVICELIST> devices(count);
    const UINT found = GetRawInputDeviceList(devices.data(), &count, sizeof(RAWINPUTDEVICELIST));
    if (found == UINT(-1))
      continue;

    for (UINT i = 0; i < found; ++i)
    {
      if (devices[i].dwType != RIM_TYPEHID)
        continue;
      RID_DEVICE_INFO info{};
      info.cbSize = sizeof(info);
      UINT size = sizeof(info);
      if (GetRawInputDeviceInfoW(devices[i].hDevice, RIDI_DEVICEINFO, &info, &size) != UINT(-1) &&
          info.dwType == RIM_TYPEHID && info.hid.usUsagePage == 0x01 && (info.hid.usUsage == 0x04 || info.hid.usUsage == 0x05) &&
          info.hid.dwVendorId == 0x054c && IsPlayStationProduct(info.hid.dwProductId))
        return true;
    }
    return false;
  }
  return false;
}

bool IsPlayStationHidInstance(std::wstring_view id)
{
  constexpr std::wstring_view usb = L"HID\\VID_054C&PID_";
  constexpr std::wstring_view bluetooth = L"_VID&0002054C_PID&";
  if (id.substr(0, usb.size()) == usb)
    id.remove_prefix(usb.size());
  else if (const auto vendor = id.find(bluetooth); vendor != id.npos)
    id.remove_prefix(vendor + bluetooth.size());
  else
    return false;

  if (id.size() < 5 || (id[4] != L'&' && id[4] != L'\\'))
    return false;
  DWORD product = 0;
  for (const wchar_t digit : id.substr(0, 4))
  {
    if (digit >= L'0' && digit <= L'9')
      product = 16 * product + (digit - L'0');
    else if (digit >= L'A' && digit <= L'F')
      product = 16 * product + (digit - L'A' + 10);
    else
      return false;
  }
  return IsPlayStationProduct(product);
}

bool HasPresentPlayStationHid()
{
  constexpr ULONG flags = CM_GETIDLIST_FILTER_ENUMERATOR | CM_GETIDLIST_FILTER_PRESENT;
  for (int attempt = 0; attempt < 2; ++attempt)
  {
    ULONG length = 0;
    if (CM_Get_Device_ID_List_SizeW(&length, L"HID", flags) != CR_SUCCESS || !length)
      return false;
    std::vector<wchar_t> ids(length);
    const CONFIGRET result = CM_Get_Device_ID_ListW(L"HID", ids.data(), length, flags);
    if (result == CR_BUFFER_SMALL)
      continue;
    if (result != CR_SUCCESS)
      return false;

    for (wchar_t *id = ids.data(); *id; id += wcslen(id) + 1)
    {
      for (wchar_t *letter = id; *letter; ++letter)
        *letter = static_cast<wchar_t>(towupper(*letter));
      if (IsPlayStationHidInstance(id))
        return true;
    }
    return false;
  }
  return false;
}

struct GlyphPair
{
  std::string_view xbox;
  std::string_view playStation;
};

struct AtlasEntry
{
  size_t offset;
  std::string_view name;
};

bool IsControllerAtlas(std::string_view xml)
{
  const auto tagEnd = xml.find('>', xml.find("<TextureAtlas "));
  if (tagEnd == xml.npos)
    return false;
  const auto openingTag = xml.substr(0, tagEnd);
  for (const auto name : {"imagePath=\"SB_KG.png\"", "imagePath=\"SB_KG_Big.png\"", "imagePath=\"SB_Operating.png\"", "imagePath=\"SB_Operating_03.png\""})
    if (openingTag.find(name) != openingTag.npos)
      return true;
  return false;
}

// Keep each image and rectangle from the game's atlas. Swap only the lookup names of paired glyphs.
std::string UsePlayStationGlyphs(std::string_view xml)
{
  constexpr std::string_view marker = "<SubTexture name=\"";
  constexpr GlyphPair menuGlyphs[] = {
      {"MENU_Cross.png", "MENU_Cross_PS4.png"},
      {"MENU_Cross_Batt.png", "MENU_Cross_PS4_Batt.png"},
      {"MENU_X1_LR.png", "MENU_PS4_LR.png"},
      {"MENU_X1_LR_Batt.png", "MENU_PS4_LR_Batt.png"},
      {"MENU_X1_Trigger.png", "MENU_PS4_Trigger.png"},
      {"MENU_X1_Trigger_Batt.png", "MENU_PS4_Trigger_Batt.png"},
      {"MENU_XboxOne_TEST.png", "MENU_PS4_03.png"},
  };
  std::vector<AtlasEntry> entries;
  for (size_t start = xml.find(marker); start != xml.npos; start = xml.find(marker, start))
  {
    const auto offset = start + marker.size();
    const auto end = xml.find('"', offset);
    if (end == xml.npos)
      return {};
    entries.push_back({offset, xml.substr(offset, end - offset)});
    start = end + 1;
  }

  std::string result(xml);
  bool swapped = false;
  // Apply edits from the end so changing a name's length cannot move a remaining offset.
  for (auto entry = entries.rbegin(); entry != entries.rend(); ++entry)
  {
    // Keep the touchpad's side prompts mapped by the game.
    if (entry->name == "KG_TP_L.png" || entry->name == "KG_TP_R.png" ||
        entry->name == "KG_PS4_TP_L.png" || entry->name == "KG_PS4_TP_R.png")
      continue;

    std::string keyGuideName;
    std::string_view alternate;
    if (entry->name.substr(0, 7) == "KG_PS4_")
    {
      keyGuideName = "KG_";
      keyGuideName.append(entry->name.substr(7));
      alternate = keyGuideName;
    }
    else if (entry->name.substr(0, 3) == "KG_")
    {
      keyGuideName = "KG_PS4_";
      keyGuideName.append(entry->name.substr(3));
      alternate = keyGuideName;
    }
    else
    {
      for (const auto &pair : menuGlyphs)
        if (entry->name == pair.xbox || entry->name == pair.playStation)
        {
          alternate = entry->name == pair.xbox ? pair.playStation : pair.xbox;
          break;
        }
    }
    if (alternate.empty() || std::none_of(entries.begin(), entries.end(), [alternate](const AtlasEntry &other) {
          return other.name == alternate;
        }))
      continue;
    result.replace(entry->offset, entry->name.size(), alternate);
    swapped = true;
  }
  return swapped ? result : std::string{};
}

void ParseControllerAtlas(void *manager, const char *data, size_t size)
{
  if (data && size && size <= 64 * 1024 && IsControllerAtlas({data, size}))
  {
    static const bool playStation = [] {
      const bool connected = HasPlayStationRawInput() || HasPresentPlayStationHid();
      LogMessage(LogLevel::Info, false, "Controller prompts: selected native %s glyphs", connected ? "PlayStation" : "Xbox");
      return connected;
    }();
    if (playStation)
    {
      const auto xml = UsePlayStationGlyphs({data, size});
      if (!xml.empty())
      {
        LogMessage(LogLevel::Success, false, "Controller prompts: mapped native PlayStation atlas");
        originalParseAtlas(manager, xml.data(), xml.size());
        return;
      }
    }
  }
  originalParseAtlas(manager, data, size);
}
} // namespace

bool ReadXInputState(DWORD pad, XINPUT_STATE &state)
{
  static const auto getState = []() -> decltype(&XInputGetState) {
    for (const wchar_t *name : {L"xinput1_4.dll", L"xinput1_3.dll", L"xinput9_1_0.dll"})
      if (HMODULE module = LoadLibraryW(name))
      {
        if (auto function = reinterpret_cast<decltype(&XInputGetState)>(GetProcAddress(module, "XInputGetState")))
          return function;
        FreeLibrary(module);
      }
    return nullptr;
  }();
  return getState && getState(pad, &state) == ERROR_SUCCESS;
}

void InstallControllerPrompts()
{
  if (!AUTO_CONTROLLER_PROMPTS)
    return;

  constexpr uint8_t expected[] = {0x40, 0x55, 0x56, 0x57, 0x41, 0x54, 0x41, 0x55};
  auto target = reinterpret_cast<LPVOID>(GetAbsoluteAddress(texture_atlas_parse_offset));
  if (!CodeReady(target, expected, sizeof(expected)))
  {
    LogMessage(LogLevel::Error, false, "Controller prompts: unexpected game code at the atlas parser");
    return;
  }
  auto result = MH_CreateHook(target, reinterpret_cast<LPVOID>(ParseControllerAtlas), reinterpret_cast<LPVOID *>(&originalParseAtlas));
  if (result == MH_OK)
    result = MH_EnableHook(target);
  if (result != MH_OK)
    LogMessage(LogLevel::Error, false, "Controller prompts: could not install the atlas hook (%s)", MH_StatusToString(result));
}
