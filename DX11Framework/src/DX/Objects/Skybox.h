#pragma once

#include "Transforms.h"
#include <d3d11_4.h>
#include <wrl.h>
#include <DirectXMath.h>


namespace Object
{
	struct SkyboxMeshData
	{
		DirectX::XMFLOAT3 Position;
		DirectX::XMFLOAT2 TexCoord;
	};


	class Skybox
	{
	public:
		Skybox(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile, Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader, Microsoft::WRL::ComPtr<ID3D11InputLayout> inputLayout, Microsoft::WRL::ComPtr<ID3D11PixelShader> pixelShader);
	
	
	
	private:


		Microsoft::WRL::ComPtr<ID3D11VertexShader> m_VertexShader;
		Microsoft::WRL::ComPtr<ID3D11InputLayout> m_InputLayout;
		Microsoft::WRL::ComPtr<ID3D11PixelShader> m_PixelShader;
		
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> BoxTexture;

		// Does not move
		const Location location{ 0, 0, 0 };


	};
}
