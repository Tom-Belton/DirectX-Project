#include "Camera.h"

namespace Object
{
	Camera::Camera(DirectX::XMVECTOR eye, DirectX::XMVECTOR at, DirectX::XMVECTOR up, Microsoft::WRL::ComPtr<ID3D11DeviceContext> _immediateContext, int windowWidth, int windowHeight)
	{
		D3D11_VIEWPORT _viewport;


		// Viewport Values
		_viewport = { 0.0f, 0.0f, (float)windowWidth, (float)windowHeight, 0.0f, 1.0f };
		_immediateContext->RSSetViewports(1, &_viewport);

		float aspect = _viewport.Width / _viewport.Height;

		Eye = eye;
		At = at;
		Up = up;

		// Converts the at to the location
		DirectX::XMFLOAT3 fLoc;
		DirectX::XMStoreFloat3(&fLoc, at);
		m_Location = Location{ Get_xyz(fLoc) };

		// Camera
		DirectX::XMStoreFloat4x4(&m_View, DirectX::XMMatrixLookToLH(eye, at, up));

		// Projection
		DirectX::XMMATRIX perspective = DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(90), aspect, 0.01f, 100.0f);
		DirectX::XMStoreFloat4x4(&m_Projection, perspective);

	}
	void Camera::Move(Location force)
	{
		DirectX::XMVECTOR right = DirectX::XMVector3Cross(At, Up);
		// Allows movement relative to the cameras direction
		DirectX::XMMATRIX dirMatrix = DirectX::XMMatrixIdentity();
		dirMatrix.r[0] = right;
		dirMatrix.r[1] = Up;
		dirMatrix.r[2] = At;

		DirectX::XMVECTOR rotatedForce = DirectX::XMVector3TransformNormal(DirectX::XMVectorSet(Get_XYZ(force), 1.0f), dirMatrix);
		
		// Update force
		DirectX::XMFLOAT3 fLoc;
		DirectX::XMStoreFloat3(&fLoc, rotatedForce);
		force = Location{ Get_xyz(fLoc) };

		m_Location += force;

		SetLocation(m_Location);
	}


	// Setters and Getters

	Location Camera::GetLocation() const { return m_Location; }
	void Camera::SetLocation(Location newLoc)
	{
		m_Location = newLoc;
		Eye = DirectX::XMVectorSet(Get_XYZ(m_Location), 1.0f);
		DirectX::XMStoreFloat4x4(&m_View, DirectX::XMMatrixLookToLH(Eye, At, Up));
	}

	Rotation Camera::GetRotation() const { return m_Rotation;}
	void Camera::SetRotation(Rotation newRot)
	{
		m_Rotation = newRot;

		// Need clean values for rotation
		static DirectX::XMVECTOR defaultAt = DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
		static DirectX::XMVECTOR defaultUp = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

		// Gets the rotation matrix
		DirectX::XMMATRIX rotMatrix = DirectX::XMMatrixRotationRollPitchYaw(Get_XYZ(m_Rotation));

		// Does the transform
		At = DirectX::XMVector3TransformNormal(defaultAt, rotMatrix);
		Up = DirectX::XMVector3TransformNormal(defaultUp, rotMatrix);

		DirectX::XMStoreFloat4x4(&m_View, DirectX::XMMatrixLookToLH(Eye, At, Up));

	}

	DirectX::XMFLOAT4X4* Camera::GetView() { return &m_View; }
	DirectX::XMFLOAT4X4* Camera::GetProjection() { return &m_Projection; }
}
