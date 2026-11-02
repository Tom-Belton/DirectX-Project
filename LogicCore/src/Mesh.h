#pragma once
#include <wrl.h>
#include <d3d11_1.h>
#include <directxmath.h>


struct MeshData
{
	Microsoft::WRL::ComPtr<ID3D11Buffer> VertexBuffer;
	Microsoft::WRL::ComPtr<ID3D11Buffer> IndexBuffer;

	UINT VBStride;
	UINT VBOffset;
	UINT IndexCount;

	
};

struct SimpleVertex
{
	DirectX::XMFLOAT3 Position;
	DirectX::XMFLOAT2 TexCoord;
	DirectX::XMFLOAT3 Normal;

	bool operator<(const SimpleVertex other) const
	{
		return memcmp((void*)this, (void*)&other, sizeof(SimpleVertex)) > 0;
	}
};

struct ComplexVertex : public SimpleVertex
{
	DirectX::XMFLOAT4 Tangent = DirectX::XMFLOAT4(1.0f, 0.0f, 0.0f, 0.0f);

	ComplexVertex() = default;
	ComplexVertex(SimpleVertex simpleContents)
	{
		Position = simpleContents.Position;
		Normal = simpleContents.Normal;
		TexCoord = simpleContents.TexCoord;
	}
};

void CalculateTangents(ComplexVertex* outVertex, SimpleVertex* objContents, unsigned int* indicies, unsigned int vertexCount, unsigned int indexCount);