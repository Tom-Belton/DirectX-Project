#pragma once

#include <DirectXMath.h>
#include "Transforms.h"


namespace Objects
{
	class Camera
	{
	public:
		Camera();


	private:
		DirectX::XMFLOAT4X4 m_View;
		DirectX::XMFLOAT4X4 m_Projection;
	};
}

