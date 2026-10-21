#include "GameObject.h"

#include "Loaders/DDSTextureLoader.h"
#include"../Util.h"

#include "Loaders/OBJLoader.h"

namespace Object
{
	GameObject::GameObject(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const char* assetFile)
	{
		m_DrawData.meshData = OBJLoader::Load(assetFile, device, true);
	
		DirectX::CreateDDSTextureFromFile(device.Get(), deviceContext.Get(), L"./Assets/Textures/Crate_COLOR.dds", nullptr, DefaultMaterial.DiffuseTexture.GetAddressOf());
		DirectX::CreateDDSTextureFromFile(device.Get(), deviceContext.Get(), L"./Assets/Textures/Crate_SPEC.dds", nullptr, DefaultMaterial.SpecularTexture.GetAddressOf());
		DirectX::CreateDDSTextureFromFile(device.Get(), deviceContext.Get(), L"./Assets/Textures/asphalt_NORMAL.dds", nullptr, DefaultMaterial.NormalTexture.GetAddressOf());
	}

	void GameObject::UpdateWorldTranspose(DirectX::XMMATRIX parentMatrix)
	{
		// Move to gpu
		// Need to update the forward vectors
		DirectX::XMMATRIX localTransform = DirectX::XMMatrixRotationRollPitchYaw(GetXYZ(m_MeshRotation)) * DirectX::XMMatrixTranslation(GetXYZ(m_LocalLocation));
		DirectX::XMMATRIX worldTransform = localTransform * DirectX::XMMatrixTranslation(GetXYZ(m_WorldLocation));

		// DirectX::XMMATRIX location = DirectX::XMMatrixTranslation(GetXYZ(WorldLocation)) * DirectX::XMMatrixTranslation(GetXYZ(LocalLocation));
		DirectX::XMStoreFloat4x4(&m_MatrixTranspose, worldTransform * parentMatrix);

	}
	DrawData GameObject::GetDrawData() const { return m_DrawData; }

	void GameObject::SetInputLayout(Microsoft::WRL::ComPtr<ID3D11InputLayout> layOut)
	{
		m_DrawData.InputLayout = layOut;
	}

	void GameObject::SetVertexShader(Microsoft::WRL::ComPtr<ID3D11VertexShader> vertShader)
	{
		m_DrawData.VertexShader = vertShader;
	}

	void GameObject::SetFragmentShader(Microsoft::WRL::ComPtr<ID3D11PixelShader> fragShader)
	{
		m_DrawData.FragmentShader = fragShader;
	}


	DirectX::XMFLOAT4X4* GameObject::GetTransposePointer() { return &m_MatrixTranspose; }

	Location GameObject::GetWorldLocation() { return Parent ? m_WorldLocation + Parent->GetLocalLocation() + Parent->GetWorldLocation() : m_WorldLocation; }
	void GameObject::SetWorldLocation(Location newLoc)
	{
		m_WorldLocation = newLoc;

		// Gets affected by the parent
		DirectX::XMFLOAT4X4 parentMatrix;
		DirectX::XMStoreFloat4x4(&parentMatrix, DirectX::XMMatrixIdentity());
		if (Parent) { parentMatrix = Parent->m_MatrixTranspose; }
		UpdateWorldTranspose(DirectX::XMLoadFloat4x4(&parentMatrix));

	}

	Location GameObject::GetLocalLocation() const { return m_LocalLocation; }
	void GameObject::SetLocalLocation(Location newLoc)
	{
		m_LocalLocation = newLoc;

		// Gets affected by the parent
		DirectX::XMFLOAT4X4 parentMatrix;
		DirectX::XMStoreFloat4x4(&parentMatrix, DirectX::XMMatrixIdentity());
		if (Parent) { parentMatrix = Parent->m_MatrixTranspose; }
		UpdateWorldTranspose(DirectX::XMLoadFloat4x4(&parentMatrix));
	}

	Rotation GameObject::GetRotation() const { return m_MeshRotation; }
	void GameObject::SetRotation(Rotation newRot)
	{
		m_MeshRotation = newRot;

		// Gets affected by the parent
		DirectX::XMFLOAT4X4 parentMatrix;
		DirectX::XMStoreFloat4x4(&parentMatrix, DirectX::XMMatrixIdentity());
		if (Parent) { parentMatrix = Parent->m_MatrixTranspose; }

		UpdateWorldTranspose(DirectX::XMLoadFloat4x4(&parentMatrix));
	}
}