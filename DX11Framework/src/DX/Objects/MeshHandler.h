#pragma once

#include <DirectXMath.h>
#include <d3d11_4.h>
#include <wrl.h>

#include "Transforms.h"



namespace Handler 
{
	namespace Mesh
	{

		struct ConstantBufferData
		{
			DirectX::XMMATRIX Projection;
			DirectX::XMMATRIX View;
			DirectX::XMMATRIX World;


			DirectX::XMMATRIX operator+=(ConstantBufferData buffer) { return DirectX::XMMatrixMultiply(World, buffer.World); }
			DirectX::XMMATRIX operator+(ConstantBufferData buffer) { return DirectX::XMMatrixMultiply(World, buffer.World); }
		};

		struct Vector3D
		{
			float X = 0.0f;
			float Y = 0.0f;
			float Z = 0.0f;
		};
		

		struct SimpleVertex
		{
			DirectX::XMFLOAT3 Position;
			DirectX::XMFLOAT4 Color;
		};

		struct Camera
		{
			DirectX::XMFLOAT4X4 View;
			DirectX::XMFLOAT4X4 Projection;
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
			MeshInfo* Child = nullptr;

			bool isVisible = true;


			Location LocalLocation = {};

			Rotation MeshRotation = {};

			DirectX::XMFLOAT4X4 WorldTranspose;
			ConstantBufferData cbData = {};

			void UpdateWorldTranspose();

			void SetGlobalLocation(Location newGlobLoc);
			Location GetGlobalLocation();


		private:
			Location GlobalLocation = {};

		};
		
		constexpr UINT SIMPLE_VERTEX_STRIDE = { sizeof(SimpleVertex) };
		constexpr UINT SIMPLE_VERTEX_OFFSET = 0;

		
		void InitConstantBuffer(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Microsoft::WRL::ComPtr<ID3D11Device>& device);
		void CreateObject(MeshInfo*& OutData, Microsoft::WRL::ComPtr<ID3D11Device>& device, SimpleVertex vertexData[], WORD indexData[], int vertexSize, int indexSize);

		void AddToDraw(MeshInfo* data);
		void Draw(MeshInfo* mesh, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Camera& camera);
		void DrawAll(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Camera& camera);


	}
}