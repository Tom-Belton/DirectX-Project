#include "InputManager.h"

#include <stdint.h>
#include <vector>

struct KeyInfo
{
	Scancode Code;
	bool IsDown;

	bool operator==(KeyInfo other) { return Code == other.Code; }
};

//std::vector<KeyInfo> keyMap = { KeyInfo{ SCANCODE_A } };

std::array<bool, SCANCODE_COUNT> _keys;

//KeyInfo::KeyInfo(Scancode code)
//{
//	this->Code = code;
//	uint8_t code = GetKeyCode(code);
//
//
//}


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

void OnKeyDown(uint8_t code)
{
	_keys[windows_scancode_table[code]] = true;

}

void OnKeyUp(uint8_t code)
{
	_keys[windows_scancode_table[code]] = false;

}

void CreateInput(Scancode code)
{
	//KeyInfo(code);

}

bool CheckKeys(LPARAM pram)
{
	uint8_t index = GetKeyCode(pram);

	OnKeyDown(index);
	OnKeyUp(index);

	if (SCANCODE_0 == index)
	{
		return true;
	}

}

