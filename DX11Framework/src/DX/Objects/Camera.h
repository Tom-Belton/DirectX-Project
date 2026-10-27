#pragma once
#include "Transforms.h"

#include <DirectXMath.h>
#include <d3d11_4.h>
#include <wrl.h>

namespace Object
{
	class Camera
	{
	public:
		Camera(DirectX::XMVECTOR eye, DirectX::XMVECTOR at, DirectX::XMVECTOR up, Microsoft::WRL::ComPtr<ID3D11DeviceContext> _immediateContext, int windowWidth, int windowHeight);
		void Move(Location force);

		Location GetLocation() const;
		void SetLocation(Location newLoc);

		Rotation GetRotation() const;
		void SetRotation(Rotation newRot);
		
		DirectX::XMFLOAT4X4* GetView();
		DirectX::XMFLOAT4X4* GetProjection();

	private:




		Location m_Location = Location{0, 0, -3.0f};
		Rotation m_Rotation = {};

		DirectX::XMVECTOR Eye;
		DirectX::XMVECTOR At;
		DirectX::XMVECTOR Up;

		DirectX::XMFLOAT4X4 m_View;
		DirectX::XMFLOAT4X4 m_Projection;
		DirectX::XMFLOAT4X4 m_Transform;
	};
}

