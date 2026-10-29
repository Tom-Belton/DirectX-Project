#pragma once

#include <d3d11.h>
#include <wrl/client.h>


namespace TextureLoader
{
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> LoadTexture(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile);

}