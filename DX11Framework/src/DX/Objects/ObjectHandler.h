#pragma once

#include <DirectXMath.h>
#include <d3d11_4.h>
#include <wrl.h>

#include <vector>

namespace Handler 
{
	namespace Object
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

			Microsoft::WRL::ComPtr<ID3D11VertexShader> VertexShader;
			Microsoft::WRL::ComPtr<ID3D11PixelShader> PixelShader;

			int IndexSize = -1;
		};
		
		constexpr UINT SIMPLE_VERTEX_STRIDE = { sizeof(Handler::Object::SimpleVertex) };
		constexpr UINT SIMPLE_VERTEX_OFFSET = 0;


		void AddToDraw(DrawData data);
		void DrawAll(Microsoft::WRL::ComPtr<ID3D11DeviceContext> deviceContext);


	}
}