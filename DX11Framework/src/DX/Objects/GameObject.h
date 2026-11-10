#pragma once

#include "Mesh.h"
#include "Transforms.h"
#include "Lighting.h"


#include <DirectXMath.h>
#include <d3d11_4.h>
#include <vector>
#include <wrl.h>


namespace Object
{
	struct ConstantBufferData
	{
		DirectX::XMMATRIX Projection;
		DirectX::XMMATRIX View;
		DirectX::XMMATRIX World;

		// Color/ Light Data
		// Material _Material;
		Light _Light;
	};

	struct DrawData 
	{
		MeshData* meshData{};
		Microsoft::WRL::ComPtr<ID3D11InputLayout> InputLayout;

		Microsoft::WRL::ComPtr<ID3D11VertexShader> VertexShader = nullptr;
		Microsoft::WRL::ComPtr<ID3D11GeometryShader> GeometryShader = nullptr;
		Microsoft::WRL::ComPtr<ID3D11PixelShader> FragmentShader = nullptr;

	};

	class GameObject
	{
	public:
		int Code = -1;

		GameObject* Parent = nullptr;
		std::vector<GameObject*> Children = {};

		ConstantBufferData cbData = {};

		GameObject(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const char* assetFile);
		GameObject(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, MeshData* mesh);

		void UpdateWorldTranspose(DirectX::XMMATRIX parentMatrix);


		Material DefaultMaterial;
		Light DirectionalLight; // Temp light

		// Getters and setters
		DrawData GetDrawData() const;

		
		void SetTextureDiffuse(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile);
		void SetTextureSpecular(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile);
		void SetTextureNormal(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile);
		
		void SetInputLayout(Microsoft::WRL::ComPtr<ID3D11InputLayout> layOut);
		void SetVertexShader(Microsoft::WRL::ComPtr<ID3D11VertexShader> vertShader);
		void SetGeometryShader(Microsoft::WRL::ComPtr<ID3D11GeometryShader> geoShader);
		void SetFragmentShader(Microsoft::WRL::ComPtr<ID3D11PixelShader> fragShader);
		

		// Transpose
		DirectX::XMFLOAT4X4* GetTransposePointer();

		Location GetWorldLocation();
		void SetWorldLocation(Location newLoc);

		Location GetLocalLocation() const;
		void SetLocalLocation(Location newLoc);

		Rotation GetRotation() const;
		void SetRotation(Rotation newRot);


	private:
		DirectX::XMFLOAT4X4 m_MatrixTranspose;

		DrawData m_DrawData = {};

		Location m_WorldLocation = {};
		Location m_LocalLocation = {};

		Rotation m_MeshRotation = {};
	};
}
