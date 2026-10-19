#pragma once

#include <DirectXMath.h>
#include <d3d11.h>
#include <wrl/client.h>

struct Material
{
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> DiffuseTexture;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> SpecularTexture;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> NormalTexture;

	ID3D11ShaderResourceView** GetMaterials();
};

struct Light
{
	DirectX::XMFLOAT4 Diffuse;
	DirectX::XMFLOAT3 Direction;
	float pad;
};