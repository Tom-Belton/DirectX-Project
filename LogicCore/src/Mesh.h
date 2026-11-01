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
	ComplexVertex(SimpleVertex* objContents, int vertexPoint)
	{
		Position = objContents[vertexPoint].Position;
		Normal = objContents[vertexPoint].Normal;
		TexCoord = objContents[vertexPoint].TexCoord;


		// Calculate TBN data
		// Formular source 
		// https://github.com/Chwen/books-1/blob/master/Mathematics.for.3D.Game.Programming.and.Computer.Graphics.Third.Edition.pdf part 7.8 page 182
		
		int arrPoint = vertexPoint % 3;
		SimpleVertex triangle[3];

		// Loads the vertex points to the triangle data
		for (SimpleVertex& vertex : triangle)
		{ 
			int point = vertexPoint + arrPoint;
			vertex = objContents[point];
			arrPoint++;

			// If mod 0, 1, 2 then use those 3, 4, 5 use those ect..
			if (arrPoint >= 3)
			{
				arrPoint = 0;
			}
		}

		


		// Calculates the Tangent and Binormal
		// [Q1x Q1y Q1z]
		// [Q2x Q2y Q2z]  Q Matrix
		float x1 = triangle[1].Position.x - triangle[0].Position.x;
		float y1 = triangle[1].Position.y - triangle[0].Position.y;
		float z1 = triangle[1].Position.z - triangle[0].Position.z;
		
		float x2 = triangle[2].Position.x - triangle[0].Position.x;
		float y2 = triangle[2].Position.y - triangle[0].Position.y;
		float z2 = triangle[2].Position.z - triangle[0].Position.z;
		

		// [s1 t1]
		// [s2 t2]		Matrix
		float s1 = triangle[1].TexCoord.x - triangle[0].TexCoord.x;
		float t1 = triangle[1].TexCoord.y - triangle[0].TexCoord.y;
		
		float s2 = triangle[2].TexCoord.x - triangle[0].TexCoord.x;
		float t2 = triangle[2].TexCoord.y - triangle[0].TexCoord.y;



		// Gets TBN
		// UV Matrix Inverse
		float UV_Inverse = (s1 * s2 - t1 * t2);
		if (UV_Inverse != 0.0f) { UV_Inverse = 1 / UV_Inverse; }
		DirectX::XMVECTOR tDir = DirectX::XMVectorSet((t2 * x1 - t2 * x2) * UV_Inverse, (t2 * y1 - t2 * y2) * UV_Inverse, (t2 * z1 - t2 * z2), 0);
		DirectX::XMVECTOR sDir = DirectX::XMVectorSet((s2 * x1 - s2 * x2) * UV_Inverse, (s2 * y1 - s2 * y2) * UV_Inverse, (s2 * z1 - s2 * z2),  0);

		DirectX::XMVECTOR vN = DirectX::XMVectorSet(Normal.x, Normal.y, Normal.z, 0);

		// Calculates the Tangent
		DirectX::XMVECTOR vTangent = DirectX::XMVectorMultiply(DirectX::XMVectorSubtract(tDir, vN), DirectX::XMVector3Dot(vN, tDir));

		DirectX::XMVECTOR tW = DirectX::XMVector4Dot(DirectX::XMVector2Cross(vN, tDir), sDir);
		float handedness = DirectX::XMVectorGetX(tW) < 0.0f ? -1.0f : 1.0f;
		vTangent = DirectX::XMVectorSetW(vTangent, handedness);

		vTangent = DirectX::XMVector4Normalize(vTangent);
		DirectX::XMStoreFloat4(&Tangent, vTangent);

	}
};