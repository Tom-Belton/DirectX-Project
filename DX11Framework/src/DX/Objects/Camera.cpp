#include "Camera.h"

namespace Object
{
	Camera::Camera(Microsoft::WRL::ComPtr<ID3D11DeviceContext> _immediateContext, int windowWidth, int windowHeight)
	{
		D3D11_VIEWPORT _viewport;


		// Viewport Values
		_viewport = { 0.0f, 0.0f, (float)windowWidth, (float)windowHeight, 0.0f, 1.0f };
		_immediateContext->RSSetViewports(1, &_viewport);

		float aspect = _viewport.Width / _viewport.Height;


		// Camera
		DirectX::XMFLOAT3 Eye = DirectX::XMFLOAT3(0, 0, -3.0f);
		DirectX::XMFLOAT3 At = DirectX::XMFLOAT3(0, 0, 0);
		DirectX::XMFLOAT3 Up = DirectX::XMFLOAT3(0, 1, 0);

		DirectX::XMStoreFloat4x4(&m_View, DirectX::XMMatrixLookAtLH(DirectX::XMLoadFloat3(&Eye), DirectX::XMLoadFloat3(&At), DirectX::XMLoadFloat3(&Up)));

		// Projection
		DirectX::XMMATRIX perspective = DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(90), aspect, 0.01f, 100.0f);
		DirectX::XMStoreFloat4x4(&m_Projection, perspective);

		// Camera Location
		DirectX::XMStoreFloat4x4(&m_WorldTranspose, DirectX::XMMatrixIdentity());
	}
	void Camera::Move(Location force)
	{
		m_Location += force;
		m_Location;

		SetLocation(m_Location);
	}





	// Setters and Getters

	Location Camera::GetLocation() const { return m_Location; }
	void Camera::SetLocation(Location newLoc)
	{
		m_Location = newLoc;
		DirectX::XMStoreFloat4x4(&m_WorldTranspose, DirectX::XMMatrixRotationRollPitchYaw(GetXYZ(m_Rotation)) * DirectX::XMMatrixTranslation(GetXYZ(m_Location)));
	}

	Rotation Camera::GetRotation() const { return m_Rotation;}
	void Camera::SetRotation(Rotation newRot)
	{
		m_Rotation = newRot;
		DirectX::XMStoreFloat4x4(&m_WorldTranspose, DirectX::XMMatrixRotationRollPitchYaw(GetXYZ(m_Rotation)) * DirectX::XMMatrixTranslation(GetXYZ(m_Location)));
	}

	DirectX::XMFLOAT4X4* Camera::GetView() { return &m_View; }
	DirectX::XMFLOAT4X4* Camera::GetProjection() { return &m_Projection; }
	DirectX::XMFLOAT4X4* Camera::GetWorldTranspose() { return &m_WorldTranspose;	}

}
