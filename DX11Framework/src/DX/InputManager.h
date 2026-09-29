#pragma once
#include "ScanCode.h"
#include <wtypes.h>
#include <cstdint>

static uint8_t GetKeyCode(LPARAM key);

void OnKeyDown(LPARAM key);
void OnKeyUp(LPARAM key);

bool IsKeyActive(Scancode code);
