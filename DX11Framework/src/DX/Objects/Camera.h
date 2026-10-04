#pragma once

#include <DirectXMath.h>

namespace Objects
{
	class Camera
	{
	public:



	private:
		DirectX::XMFLOAT4X4 m_View;
		DirectX::XMFLOAT4X4 m_Projection;
	};
}

