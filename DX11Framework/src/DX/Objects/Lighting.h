#pragma once

#include <DirectXMath.h>

struct Material
{
	DirectX::XMFLOAT4 Ambient;
	DirectX::XMFLOAT4 Diffuse;
	float Specular = 0.0f;
	DirectX::XMFLOAT3 pad;
};

struct Light
{
	DirectX::XMFLOAT4 Diffuse;
	DirectX::XMFLOAT3 Direction;
	float pad;
};