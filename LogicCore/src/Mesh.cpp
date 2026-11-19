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
	DirectX::XMVECTOR* tan1 = new DirectX::XMVECTOR[indexCount](DirectX::XMVectorSet(0,0,0,0));
	DirectX::XMVECTOR* tan2 = new DirectX::XMVECTOR[indexCount](DirectX::XMVectorSet(0, 0, 0, 0));

	



	for (int j = 0; j < indexCount; j+=3)
	{
		SimpleVertex triangle[3];
		triangle[0] = objContents[indices[j]];
		triangle[1] = objContents[indices[j + 1]];
		triangle[2] = objContents[indices[j + 2]];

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
		DirectX::XMVECTOR tDir = DirectX::XMVectorSet((t2 * x1 - t1 * x2) * UV_Inverse, (t2 * y1 - t1 * y2) * UV_Inverse, (t2 * z1 - t1 * z2) * UV_Inverse, 0);
		DirectX::XMVECTOR sDir = DirectX::XMVectorSet((s1 * x2 - s2 * x1) * UV_Inverse, (s1 * y2 - s2 * y1) * UV_Inverse, (s1 * z1 - s1 * z1) * UV_Inverse, 0);

		tan1[j] = DirectX::XMVectorAdd(tan1[j], tDir);
		tan1[j+1] = DirectX::XMVectorAdd(tan1[j+1], tDir);
		tan1[j+2] = DirectX::XMVectorAdd(tan1[j+2], tDir);

		tan2[j] = DirectX::XMVectorAdd(tan2[j], sDir);
		tan2[j+1] = DirectX::XMVectorAdd(tan2[j+1], sDir);
		tan2[j+2] = DirectX::XMVectorAdd(tan2[j+2], sDir);
	}

	for (int j = 0; j < vertexCount; j++)
	{
		// Gets Normal
		DirectX::XMVECTOR vN = DirectX::XMVectorSet(outVertex[j].Normal.x, outVertex[j].Normal.y, outVertex[j].Normal.z, 0);

		// Calculates the Tangentx

		DirectX::XMVECTOR vTangent = DirectX::XMVectorSubtract(tan1[j], DirectX::XMVectorMultiply(vN, DirectX::XMVector3Dot(vN, tan1[j])));
		vTangent = DirectX::XMVector3Normalize(vTangent);

		DirectX::XMVECTOR tW = DirectX::XMVector3Dot(DirectX::XMVector3Cross(vN, tan1[j]), tan2[j]);
		float handedness = DirectX::XMVectorGetX(tW) < 0.0f ? -1.0f : 1.0f;
		vTangent = DirectX::XMVectorSetW(vTangent, handedness);

		DirectX::XMStoreFloat4(&outVertex[j].Tangent, vTangent);
	}
	delete[] tan1;
	delete[] tan2;
}
