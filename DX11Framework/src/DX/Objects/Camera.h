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
		Camera(Microsoft::WRL::ComPtr<ID3D11DeviceContext> _immediateContext, int windowWidth, int windowHeight);
		void Move(Location force);

		Location GetLocation() const;
		void SetLocation(Location newLoc);

		Rotation GetRotation() const;
		void SetRotation(Rotation newRot);
		
		DirectX::XMFLOAT4X4* GetView();
		DirectX::XMFLOAT4X4* GetProjection();
		DirectX::XMFLOAT4X4* GetWorldTranspose();

	private:
		Location m_Location = {};
		Rotation m_Rotation = {};

		DirectX::XMFLOAT4X4 m_WorldTranspose;
		DirectX::XMFLOAT4X4 m_View;
		DirectX::XMFLOAT4X4 m_Projection;
	};
}

