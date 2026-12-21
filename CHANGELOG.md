# Changelog

Each release needs a `## <version>` section here matching `VERSION`. The release workflow publishes that section as the GitHub release notes and fails if it is missing.

## 1.9.7

- Fixed borderless windowed starting with the picture at a smaller resolution than the selected one (for example 2560x1440 instead of 3440x1440) until the resolution was toggled in the settings.

## 1.9.6

- Fixed false Sen and experience loss notifications after death when Disable Death Penalties is enabled. Dragonrot still follows its own setting.
- Automatically selects the game's PlayStation or Xbox button prompts at startup based on the connected controller. In Input Device Options, choose Controller for on-screen prompts. Restart the game when switching controller families.

## 1.9.5

- SekiroTSR/ReShade compatibility: the Present hook uses the game's existing swap chain instead of creating a second, hidden swap chain that ReShade addons also initialize. Swap chain capture also works with windowed HDR disabled.

## 1.9.4

- Fixed the dimming behind menu tutorial pop-ups (for example Reflection of Strength) stopping at the edges of the 16:9 area instead of covering the whole picture.

## 1.9.3

- The idol menu and the shop menu follow HUD Layout Screen Edges: their list and title move to the left edge of the picture instead of staying in the 16:9 area. The dark side behind them is only made taller on a picture taller than 16:9, never wider, and the dimming of the idol menu still covers the whole picture.

## 1.9.2

- Fixed the dimming behind conversations (and the other backdrops of movies that stay loaded) not following a change of HUD Layout or Aspect Ratio made while playing; it stayed at the size of the layout the game started with.

## 1.9.1

- Fixed the dimming behind the event texts (Sculptor's Idol Found, Shinobi Execution, Dragonrot, ...): it now fills the whole picture on every aspect ratio, also when the picture is taller than 16:9 (16:10, 4:3).
- Fixed the dimming behind conversations and item notifications, which stopped at the edge of the 16:9 area.
- Fixed the dark side of the shop menu, which stopped short of the top and bottom edges on a picture taller than 16:9.

## 1.9.0

- New choice **Quit Game to Desktop** in the confirmation of Quit Game (Yes, Quit Game to Desktop; B or Esc answers No): it saves and then closes the game as soon as the title screen comes up, instead of stopping at the title screen and its network connection.
- New option **Skip Press Any Button** in Game Options (on by default) skips the title screen's fade-in, the "press any button" wait, the Information dialog and the notice that the game was not closed with Quit Game.

## 1.8.1

- New option Hide Lock-on Dot (Camera Options, off by default) hides the dot on the locked-on target.

## 1.8.0

- With Windows HDR on, the interface (HUD and menus) no longer disappears after minimizing the game or switching between Fullscreen, Windowed and Borderless Windowed, also when the size changes with the mode (e.g. Fullscreen at 2560x1440 to a 2560x1080 window). 1.7.2 did not fix this. The 3D picture was still drawn, and only a restart of the game brought the interface back.
- `SekiroFPSUnlockAndMoreNative.log` shows when the HDR state changes.

## 1.7.2

- Fixed the interface (HUD and menus) disappearing after switching between Fullscreen and Borderless Windowed, or after Alt+Tab, until the game was restarted. This fix is for setups with Windows HDR turned on. I could not test it with HDR myself. If the interface still disappears, with or without HDR, please send `SekiroFPSUnlockAndMoreNative.log` (check that its first line shows 1.7.2).
- Borderless and Windowed HDR now tell Windows the brightness range of your display, as the graphics driver does in Fullscreen. HDR in a window should look closer to Fullscreen HDR, with less clipping of bright areas.
- `SekiroFPSUnlockAndMoreNative.log` shows the display's brightness range as `HDR10 metadata`.

## 1.7.1

- Screen Resolution in Windowed and Borderless Windowed lists the display's modes that are larger than the desktop, e.g. NVIDIA DSR resolutions, as Fullscreen does. They were left out because the list was capped at the desktop size.

## 1.7.0

- Borderless Fullscreen no longer restyles and re-places the game window on every frame. The mod compared the whole window style with its borderless style, but the system always adds `WS_CLIPSIBLINGS` to the window, so they never matched and every frame paid for a window style change and a move. This costs main-thread time everywhere and a lot under Wine/Proton (Steam Deck, Linux), where each of these calls goes through the wineserver.
- The log line for the borderless window also shows the window's style.

## 1.6.0

- The dark backdrop of the Remnants screen now covers the whole picture on wider and narrower pictures (e.g. 21:9), not only the centre.
- Minimizing the game (e.g. Alt+Tab) no longer lets the mod resize the minimized window or re-place the HUD, which should stop the interface from disappearing afterwards.
- `SekiroFPSUnlockAndMoreNative.log` now lists the Windows version, GPUs, settings and loaded DLLs, and records window, HUD and swap chain changes, to make bug reports easier to investigate.

## 1.5.0

- With HUD Layout Screen Edges, the frame of the player's posture bar and its posture break effects stay in the centre with the bar; they were moved to the left with the health bar on wider pictures.

## 1.4.0

- The red vignette and the fade to black of the death screen show again with HUD Layout 16:9 or Screen Edges on a picture wider than 16:9 (e.g. 21:9 or Fill Screen on an ultrawide); they only showed with Stretch. Their backgrounds still cover the whole picture.

## 1.3.0

- HDR works in windowed and borderless mode, not only in exclusive fullscreen, when HDR is turned on for the display in Windows. The game's swap chain is then created with the flip model and shown with the HDR10 colour space, also in fullscreen; without Windows HDR nothing changes. `EnableWindowedHdr = 0` in the INI turns it off, e.g. if another mod that hooks the swap chain does not get along with it.
- Disable Camera Autorotate no longer takes away the gamepad's camera stick: small tilts turned nothing and a full tilt only turned the camera after a delay. It now works the same with a gamepad and a mouse.

## 1.2.0

- The mod's settings rows are shown in the game's language: English, French, Italian, German, Spanish, Portuguese (Brazil), Polish, Russian, Japanese, Korean, Simplified Chinese, Traditional Chinese or Thai.
- HUD Layout replaces Stretch HUD, with a new choice, Screen Edges (the default): on a picture that is not 16:9 the HUD elements move to its edges, the health, boss bars and counters to the sides on wider pictures and to the top and bottom on narrower ones, while the posture bars stay in the centre. Stretch and 16:9 work as Stretch HUD on and off did. The setting stays under the INI key `StretchHud` (0 = 16:9, 1 = Stretch, 2 = Screen Edges).
- The black screen, the fades and the vignettes always cover the whole picture, and the black backgrounds of the loading screens, the death screen, the idol menu and the notifications (items, skills, events, messages, tutorials) cover it too. The save icon moves to its corner with Screen Edges.
- Refresh Rate in the graphics settings: Auto (left to the driver) or a rate of the display, applied right away in fullscreen.
- A chosen Aspect Ratio applies from the start; it applied only after a setting was changed.
- The HUD follows the render resolution also when the game creates it with another size, e.g. in fullscreen 2560 x 1080.

## 1.1.1

- The game starts with your sound volumes instead of its defaults, so the logos and the title no longer play loud until the save is loaded. The music, sound effects and voice volumes are remembered in `SekiroFPSUnlockAndMoreNative.ini` whenever they change; the first start after updating still uses the defaults.

## 1.0

- First release, based on SekiroImGui. The settings are rows in the game's own Settings menu instead of an overlay window, saved to `SekiroFPSUnlockAndMoreNative.ini` (log: `SekiroFPSUnlockAndMoreNative.log`).
- FPS unlock (up to 300 fps, also on loading screens) with the running and sprint speed fixes, VSync, autoloot, logos skip, death penalties and dragonrot toggles, camera reset and autorotate toggles, field of view.
- Screen Mode offers Borderless Windowed. A resolution change in borderless mode is applied to a plain window first and the screen is covered again afterwards, also when the resolution is the screen's own.
- Aspect Ratio (fill, 4:3, 16:10, 16:9, 21:9) and Stretch HUD. Stretch HUD applies at once, no resolution change needed. Off keeps the HUD at 16:9, with the vignettes, fades, awareness markers and animation culling fixed for other picture shapes.
- The game window is followed when the game recreates it, so changing the resolution does not close the game. Nothing is hooked or patched before the game has finished starting up.
