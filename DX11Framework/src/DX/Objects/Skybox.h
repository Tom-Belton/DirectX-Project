#pragma once

#include "Transforms.h"
#include "Mesh.h"

#include <d3d11_4.h>
#include <wrl.h>
#include <DirectXMath.h>


namespace Object
{
	struct SkyboxMeshData
	{
		DirectX::XMFLOAT3 Position;
		DirectX::XMFLOAT3 TexCoord;
	};


	class Skybox
	{
	public:

		MeshData* m_Mesh = {};

		Microsoft::WRL::ComPtr<ID3D11VertexShader> VertexShader;
		Microsoft::WRL::ComPtr<ID3D11InputLayout> InputLayout;
		Microsoft::WRL::ComPtr<ID3D11PixelShader> FragmentShader;

		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> BoxTexture;

		static Microsoft::WRL::ComPtr<ID3D11DepthStencilState> SkyboxStencil;
		static Microsoft::WRL::ComPtr<ID3D11RasterizerState> SkyboxRasterizerState;


		Skybox(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile, Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader, Microsoft::WRL::ComPtr<ID3D11InputLayout> inputLayout, Microsoft::WRL::ComPtr<ID3D11PixelShader> pixelShader);
	
	private:


		
		

		// Does not move
		const Location location{ 0, 0, 0 };


	};
}
