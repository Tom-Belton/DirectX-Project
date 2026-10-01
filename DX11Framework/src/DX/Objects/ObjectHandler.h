#pragma once

#include <DirectXMath.h>

namespace Handler 
{
	namespace Object
	{
		struct SimpleVertex
		{
			DirectX::XMFLOAT3 Position;
			DirectX::XMFLOAT4 Color;
		};

		struct ObjectData
		{
			void func();
		};


	}
}