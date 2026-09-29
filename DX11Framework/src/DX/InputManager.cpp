#include "InputManager.h"

#include <array>   
#include <vector>

std::array<bool, SCANCODE_COUNT> _keys;

uint8_t GetKeyCode(uint8_t code)
{
	WORD keyFlags = HIWORD(code);

	WORD scanCode = LOBYTE(keyFlags);
	// distinguishs left and right keys i.e ctrl & shift
	WORD isExtendedKey = (keyFlags & KF_EXTENDED) == KF_EXTENDED;

	if (isExtendedKey)
	{
		scanCode = MAKEWORD(scanCode, 0xE0);
	}
	uint8_t index = LOBYTE(scanCode);
	if (HIBYTE(scanCode))
	{
		index |= 0x80;
	}

	return index;
}

void OnKeyDown(LPARAM key)
{
	uint8_t code = GetKeyCode(key);
	_keys[windows_scancode_table[code]] = true;
}

void OnKeyUp(LPARAM key)
{
	uint8_t code = GetKeyCode(key);
	_keys[windows_scancode_table[code]] = false;
}

bool IsKeyActive(Scancode code)
{
	return _keys[code];
}
