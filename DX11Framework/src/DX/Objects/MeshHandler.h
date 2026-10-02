#pragma once

#include <DirectXMath.h>
#include <d3d11_4.h>
#include <wrl.h>


namespace Handler 
{
	namespace Mesh
	{

		struct SimpleVertex
		{
			DirectX::XMFLOAT3 Position;
			DirectX::XMFLOAT4 Color;
		};

		struct DrawData
		{

			Microsoft::WRL::ComPtr<ID3D11Buffer> VertexBuffer;
			Microsoft::WRL::ComPtr<ID3D11Buffer> IndexBuffer;

			Microsoft::WRL::ComPtr<ID3D11VertexShader> VertexShader = nullptr;
			Microsoft::WRL::ComPtr<ID3D11PixelShader> PixelShader = nullptr;


			unsigned int IndexSize = 0;

		};

		struct MeshInfo : public DrawData
		{

		};
		
		constexpr UINT SIMPLE_VERTEX_STRIDE = { sizeof(SimpleVertex) };
		constexpr UINT SIMPLE_VERTEX_OFFSET = 0;



		void CreateObject(MeshInfo*& OutData, Microsoft::WRL::ComPtr<ID3D11Device>& device, SimpleVertex vertexData[], WORD indexData[], int vertexSize, int indexSize);

		void AddToDraw(MeshInfo* data);
		void DrawAll(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext);


	}
}