#pragma once
#include "ScanCode.h"
#include <wtypes.h>


uint8_t GetKeyCode(uint8_t code);
void OnKeyDown(uint8_t code);
void OnKeyUp(uint8_t code);

void CreateInput(Scancode code);
bool CheckKeys(LPARAM pram);