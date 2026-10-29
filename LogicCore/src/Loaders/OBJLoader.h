#pragma once
#include "../Mesh.h"
#include <d3d11_1.h>

#include <windows.h>
#include <fstream>		//For loading in an external file
#include <vector>		//For storing the XMFLOAT3/2 variables
#include <map>			//For fast searching when re-creating the index buffer



namespace OBJLoader
{

	void Unload(const char* filepath);

	//The only method you'll need to call
	MeshData* Load(const char* filename, Microsoft::WRL::ComPtr<ID3D11Device>& _pd3dDevice, bool invertTexCoords = true);

	//Helper methods for the above method
	//Searches to see if a similar vertex already exists in the buffer -- if true, we re-use that index
	bool FindSimilarVertex(const SimpleVertex& vertex, std::map<SimpleVertex, unsigned short>& vertToIndexMap, unsigned short& index);

	//Re-creates a single index buffer from the 3 given in the OBJ file
	void CreateIndices(const std::vector<DirectX::XMFLOAT3>& inVertices, const std::vector<DirectX::XMFLOAT2>& inTexCoords, const std::vector<DirectX::XMFLOAT3>& inNormals, std::vector<unsigned short>& outIndices, std::vector<DirectX::XMFLOAT3>& outVertices, std::vector<DirectX::XMFLOAT2>& outTexCoords, std::vector<DirectX::XMFLOAT3>& outNormals);
};