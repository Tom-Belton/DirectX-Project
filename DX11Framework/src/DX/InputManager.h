#pragma once
#include "ScanCode.h"
#include <wtypes.h>
#include <cstdint>

uint8_t GetKeyCode(uint8_t code);

void OnKeyDown(LPARAM key);
void OnKeyUp(LPARAM key);

bool IsKeyActive(Scancode code);
