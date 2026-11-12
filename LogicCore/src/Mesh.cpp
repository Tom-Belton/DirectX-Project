#include "Mesh.h"


// Calculate TBN data
// Formular source 
// https://github.com/Chwen/books-1/blob/master/Mathematics.for.3D.Game.Programming.and.Computer.Graphics.Third.Edition.pdf part 7.8 page 182
void CalculateTangents(ComplexVertex* outVertex, SimpleVertex* objContents, unsigned int* indices, unsigned int vertexCount, unsigned int indexCount)
{
	// Creates the complexVertesies
	for (int i = 0; i < vertexCount; i++)
	{
		outVertex[i] = ComplexVertex(objContents[i]);
	}

	// Tangents
	DirectX::XMVECTOR tan1[3]{};
	DirectX::XMVECTOR tan2[3]{};

	for (int i = 0; i < indexCount; i+=3)
	{

		int arrPoint = i % 3;
		SimpleVertex triangle[3];
		triangle[0] = objContents[indices[i]];
		triangle[1] = objContents[indices[i + 1]];
		triangle[2] = objContents[indices[i + 2]];

		// Loads the vertex points to the triangle data
		for (SimpleVertex& vertex : triangle)
		{
			int point = i + arrPoint;
			vertex = objContents[point];
			arrPoint++;
			arrPoint %= 3; // Resets to 0 if greater than 3

		}

		for (int j = 0; j < 3; j++)
		{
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

			// UV Matrix Inverse
			float UV_Inverse = (s1 * t2 - s2 * t1);
			if (UV_Inverse != 0.0f) { UV_Inverse = 1 / UV_Inverse; }
			DirectX::XMVECTOR tDir = DirectX::XMVectorSet((t2 * x1 - t1 * x2) * UV_Inverse, (t2 * y1 - t1 * y2) * UV_Inverse, (t2 * z1 - t1 * z2), 0);
			DirectX::XMVECTOR sDir = DirectX::XMVectorSet((s2 * x1 - s1 * x2) * UV_Inverse, (s2 * y1 - s1 * y2) * UV_Inverse, (s2 * z1 - s1 * z2), 0);

			tan1[0] = DirectX::XMVectorAdd(tan1[0], tDir);
			tan1[1] = DirectX::XMVectorAdd(tan1[1], tDir);
			tan1[2] = DirectX::XMVectorAdd(tan1[2], tDir);

			tan2[0] = DirectX::XMVectorAdd(tan2[0], sDir);
			tan2[1] = DirectX::XMVectorAdd(tan2[1], sDir);
			tan2[2] = DirectX::XMVectorAdd(tan2[2], sDir);
		}
		

		for (int j = 0; j < 3; j++)
		{
			// Gets Normal
			DirectX::XMVECTOR vN = DirectX::XMVectorSet(outVertex[i + j].Normal.x, outVertex[i + j].Normal.y, outVertex[i+ j].Normal.z, 0);

			// Calculates the Tangent
			DirectX::XMVECTOR vTangent = DirectX::XMVectorMultiply(DirectX::XMVectorSubtract(tan1[j], vN), DirectX::XMVector3Dot(vN, tan1[j]));

			DirectX::XMVECTOR tW = DirectX::XMVector4Dot(DirectX::XMVector2Cross(vN, tan1[j]), tan2[j]);
			float handedness = DirectX::XMVectorGetX(tW) < 0.0f ? -1.0f : 1.0f;
			vTangent = DirectX::XMVectorSetW(vTangent, handedness);

			vTangent = DirectX::XMVector4Normalize(vTangent);
			DirectX::XMStoreFloat4(&outVertex[i + j].Tangent, vTangent);
		}

		
		
	}

}
