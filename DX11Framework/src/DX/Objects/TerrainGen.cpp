#include "TerrainGen.h"
#include <vector>
namespace TerrainGen
{
	MeshData CreateGrid(Microsoft::WRL::ComPtr<ID3D11Device> device, float width, float height, float colums, float rows)
	{
		// Create Vertex
		float strideWidth = width / rows;
		float strideHeight = height / colums;

		float U_Stride = 1.0f / strideWidth;
		float V_Stride = 1.0f / strideHeight;

		float StartPoint = 0.0f;

		std::vector<SimpleVertex> vetices = {};
		// Generate Vertex
		int x = 0;
		int y = 0;

		int u = 0;
		int v = 0;

		// Height
		for (int i = 0; i < colums; i++)
		{

			// Width
			for (int j = 0; j < rows; j++)
			{
				// Text cord too big
				vetices.push_back(SimpleVertex{DirectX::XMFLOAT3(x, y, 0), DirectX::XMFLOAT2(u, v) ,DirectX::XMFLOAT3(0, 0, 1)});

				u += U_Stride;
				x += strideWidth;
			}
			v += V_Stride;
			y += strideHeight;
			
		}

		SimpleVertex* simpleVertex = new SimpleVertex[vetices.size()];
		for (int i = 0; i < vetices.size(); i++)
		{
			simpleVertex[i] = vetices[i];
		}

		// Genertate Indices
		std::vector<unsigned int> indexList = {};
		for (int i = 0; i < colums; i++)
		{
			for (int j = 0; j < rows; j++)
			{
				int a = i * j;
				int b = (i + 1) * j;
				int c = i * (j + 1);

				int d = (i + 1) * (j + 1);

				// Square
				// Traingle a
				indexList.push_back(a);
				indexList.push_back(b);
				indexList.push_back(c);

				// triangle b
				indexList.push_back(c);
				indexList.push_back(d);
				indexList.push_back(b);
				// ~Square
			}
		}
		
		unsigned int* indexArray = new unsigned int[indexList.size()];
		
		for (int i = 0; i < indexList.size(); i++)
		{
			indexArray[i] = indexList[i];
		}

		// ~Genertate Indices

		// Generate Mesh
		MeshData returnData{};

		ComplexVertex* complexVertex = new ComplexVertex[vetices.size()];
		CalculateTangents(complexVertex, simpleVertex, indexArray, vetices.size(), indexList.size());

		Microsoft::WRL::ComPtr<ID3D11Buffer> vertexBuffer;

		D3D11_BUFFER_DESC bd;
		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(ComplexVertex) * vetices.size();
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = 0;

		D3D11_SUBRESOURCE_DATA InitData;
		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = complexVertex;

		device->CreateBuffer(&bd, &InitData, vertexBuffer.GetAddressOf());

		returnData.VertexBuffer = vertexBuffer;
		returnData.VBOffset = 0;
		returnData.VBStride = sizeof(ComplexVertex);

		Microsoft::WRL::ComPtr<ID3D11Buffer> indexBuffer;

		ZeroMemory(&bd, sizeof(bd));
		bd.Usage = D3D11_USAGE_DEFAULT;
		bd.ByteWidth = sizeof(unsigned int) * indexList.size();
		bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
		bd.CPUAccessFlags = 0;

		ZeroMemory(&InitData, sizeof(InitData));
		InitData.pSysMem = indexArray;
		device->CreateBuffer(&bd, &InitData, indexBuffer.GetAddressOf());

		returnData.IndexCount = indexList.size();
		returnData.IndexBuffer = indexBuffer;

		return returnData;
	}
}

