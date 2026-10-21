#pragma once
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

	struct SimpleVertex
	{
		DirectX::XMFLOAT3 Position;
		DirectX::XMFLOAT3 Normal;
		DirectX::XMFLOAT2 TexCoord;
	};

	struct DrawData
	{
		Microsoft::WRL::ComPtr<ID3D11InputLayout> InputLayout;
		Microsoft::WRL::ComPtr<ID3D11Buffer> VertexBuffer;
		Microsoft::WRL::ComPtr<ID3D11Buffer> IndexBuffer;

		Microsoft::WRL::ComPtr<ID3D11VertexShader> VertexShader = nullptr;
		Microsoft::WRL::ComPtr<ID3D11PixelShader> FragmentShader = nullptr;

		unsigned int IndexSize = 0;

	};

	class GameObject
	{
	public:
		int Code = -1;

		GameObject* Parent = nullptr;
		std::vector<GameObject*> Children = {};

		ConstantBufferData cbData = {};

		GameObject(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, SimpleVertex vertexData[], WORD indexData[], int vertexSize, int indexSize);
		GameObject();

		void UpdateWorldTranspose(DirectX::XMMATRIX parentMatrix);


		Material DefaultMaterial;
		Light DirectionalLight; // Temp light

		// Getters and setters
		DrawData GetDrawData() const;

		void SetInputLayout(Microsoft::WRL::ComPtr<ID3D11InputLayout> layOut);
		void SetVertexShader(Microsoft::WRL::ComPtr<ID3D11VertexShader> vertShader);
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
