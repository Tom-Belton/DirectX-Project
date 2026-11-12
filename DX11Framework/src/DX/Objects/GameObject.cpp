#include "GameObject.h"

#include "Loaders/TextureLoader.h"
#include "../../Util.h"

#include "Loaders/OBJLoader.h"

namespace Object
{
	GameObject::GameObject(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const char* assetFile)
	{
		m_DrawData.meshData = OBJLoader::Load(assetFile, device, true);
	
		// Sets default texture
		SetTextureDiffuse(device, deviceContext, L"./Assets/Textures/Crate_COLOR.dds");
		SetTextureSpecular(device, deviceContext, L"./Assets/Textures/Crate_SPEC.dds");
		SetTextureNormal(device, deviceContext, L"./Assets/Textures/Crate_NRM.dds");

		DirectionalLight.Diffuse = { 0.6f, 0.6f, 0.6f, 1.0f };
	}

	GameObject::GameObject(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, MeshData* mesh)
	{
		m_DrawData.meshData = mesh;

		SetTextureDiffuse(device, deviceContext, L"./Assets/Textures/Crate_COLOR.dds");
		SetTextureSpecular(device, deviceContext, L"./Assets/Textures/Crate_SPEC.dds");
		SetTextureNormal(device, deviceContext, L"./Assets/Textures/Crate_NRM.dds");
	}

	void GameObject::UpdateWorldTranspose(DirectX::XMMATRIX parentMatrix)
	{
		// Move to gpu
		// Need to update the forward vectors
		DirectX::XMMATRIX localTransform = DirectX::XMMatrixRotationRollPitchYaw(Get_XYZ(m_MeshRotation)) * DirectX::XMMatrixTranslation(Get_XYZ(m_LocalLocation));
		DirectX::XMMATRIX worldTransform = localTransform * DirectX::XMMatrixTranslation(Get_XYZ(m_WorldLocation));

		// DirectX::XMMATRIX location = DirectX::XMMatrixTranslation(GetXYZ(WorldLocation)) * DirectX::XMMatrixTranslation(GetXYZ(LocalLocation));
		DirectX::XMStoreFloat4x4(&m_MatrixTranspose, worldTransform * parentMatrix);

	}
	// Setters and getters
	DrawData GameObject::GetDrawData() const { return m_DrawData; }
	void GameObject::SetTextureDiffuse(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile)
	{
		DefaultMaterial.DiffuseTexture = TextureLoader::LoadTexture(device, deviceContext, assetFile);
	}

	void GameObject::SetTextureSpecular(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile)
	{
		DefaultMaterial.SpecularTexture = TextureLoader::LoadTexture(device, deviceContext, assetFile);
	}

	void GameObject::SetTextureNormal(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile)
	{
		DefaultMaterial.NormalTexture = TextureLoader::LoadTexture(device, deviceContext, assetFile);
	}

	void GameObject::SetInputLayout(Microsoft::WRL::ComPtr<ID3D11InputLayout> layOut)
	{
		m_DrawData.InputLayout = layOut;
	}

	void GameObject::SetVertexShader(Microsoft::WRL::ComPtr<ID3D11VertexShader> vertShader)
	{
		m_DrawData.VertexShader = vertShader;
	}

	void GameObject::SetGeometryShader(Microsoft::WRL::ComPtr<ID3D11GeometryShader> geoShader)
	{
		m_DrawData.GeometryShader = geoShader;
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