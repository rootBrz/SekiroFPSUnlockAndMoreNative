#pragma once

#include <windows.h>
#include <xinput.h>

bool ReadXInputState(DWORD pad, XINPUT_STATE &state);
void InstallControllerPrompts();
