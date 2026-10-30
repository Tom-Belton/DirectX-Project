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
	DirectX::XMFLOAT3 Tangent = DirectX::XMFLOAT3(1.0f, 0.0f, 0.0f);
	DirectX::XMFLOAT3 Binormals = DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f);

	ComplexVertex(SimpleVertex* objContents, int vertexPoint)
	{

		// Calculate TBN data
		
		// Formular source 
		// https://github.com/Chwen/books-1/blob/master/Mathematics.for.3D.Game.Programming.and.Computer.Graphics.Third.Edition.pdf part 7.8 page 182
		
		int arrPoint = vertexPoint % 3;
		SimpleVertex triangle[3];

		// Loads the vertex points to the triangle data
		for (SimpleVertex& vertex : triangle)
		{ 
			vertex = objContents[vertexPoint];
			arrPoint++;

			// If mod 0, 1, 2 then use those 3, 4, 5 use those ect..
			if (arrPoint >= 3)
			{
				arrPoint = 0;
				vertexPoint--;
			}
			else { vertexPoint++; }
		}

		// Calculates the Tangent and Binormal
	}
};