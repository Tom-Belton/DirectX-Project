#include "OBJLoader.h"
#include <string>

#include <map>

namespace OBJLoader
{
	struct StoredMeshInfo
	{
		MeshData meshData;
		int numInstances = 0;


	};

	static std::map<const char*, StoredMeshInfo> LoadedMesh = {};

	static void NewMeshUniqueObject(const char* filePath, MeshData data)
	{


		// 1 because there is one object using it
		StoredMeshInfo newInfo{ data, 1 };
		LoadedMesh.insert({ filePath, newInfo });
	}

	static MeshData* GiveMeshToObject(const char* key)
	{
		std::map<const char*, StoredMeshInfo>::iterator mesh = LoadedMesh.find(key);
		if (mesh == LoadedMesh.end()) { return nullptr; }
		LoadedMesh[key].numInstances++;
		return &LoadedMesh[key].meshData;

	}
	void Unload(const char* filepath)
	{
		std::map<const char*, StoredMeshInfo>::iterator mesh = LoadedMesh.find(filepath);
		if (mesh == LoadedMesh.end()) { return; }
		LoadedMesh[filepath].numInstances--;
		
		// If now instance uses it
		if (LoadedMesh[filepath].numInstances > 0) { return; }
		LoadedMesh.erase(filepath);

	}

	bool FindSimilarVertex(const SimpleVertex& vertex, std::map<SimpleVertex, unsigned int>& vertToIndexMap, unsigned int& index)
	{
		auto it = vertToIndexMap.find(vertex);

		if (it == vertToIndexMap.end())
		{
			return false;
		}
		else
		{
			index = it->second;
			return true;
		}
	}

	void CreateIndices(const std::vector<DirectX::XMFLOAT3>& inVertices,
		const std::vector<DirectX::XMFLOAT2>& inTexCoords,
		const std::vector<DirectX::XMFLOAT3>& inNormals,
		std::vector<unsigned int>& outIndices,
		std::vector<DirectX::XMFLOAT3>& outVertices,
		std::vector<DirectX::XMFLOAT2>& outTexCoords,
		std::vector<DirectX::XMFLOAT3>& outNormals)
	{
		// Mapping from an already-existing SimpleVertex to its corresponding index
		std::map<SimpleVertex, unsigned int> vertToIndexMap;

		std::pair<SimpleVertex, unsigned int> pair;

		int numVertices = inVertices.size();

		for (int i = 0; i < numVertices; ++i) //For each vertex
		{
			SimpleVertex vertex = { inVertices[i],  inTexCoords[i], inNormals[i] };

			unsigned int index;
			// See if a vertex already exists in the buffer that has the same attributes as this one
			bool found = FindSimilarVertex(vertex, vertToIndexMap, index);

			if (found) //if found, re-use it's index for the index buffer
			{
				outIndices.push_back(index);
			}
			else //if not found, add it to the buffer
			{
				outVertices.push_back(vertex.Position);
				outTexCoords.push_back(vertex.TexCoord);
				outNormals.push_back(vertex.Normal);

				unsigned int newIndex = (unsigned int)outVertices.size() - 1;

				outIndices.push_back(newIndex);

				//Add it to the map
				pair.first = vertex;
				pair.second = newIndex;

				//vertToIndexMap.insert(pair);
			}
		}
	}

	

	//WARNING: This code makes a big assumption -- that your models have texture coordinates AND normals which they should have anyway (else you can't do texturing and lighting!)
	//If your .obj file has no lines beginning with "vt" or "vn", then you'll need to change the Export settings in your modelling software so that it exports the texture coordinates 
	//and normals. If you still have no "vt" lines, you'll need to do some texture unwrapping, also known as UV unwrapping.
	MeshData* Load(const char* filename, Microsoft::WRL::ComPtr<ID3D11Device>& _pd3dDevice, bool invertTexCoords)
	{
		// If already loaded
		MeshData* existingData = GiveMeshToObject(filename);
		if (existingData) { return existingData; }
		
		
		// Else
		std::string binaryFilename = filename;
		binaryFilename.append("Binary");
		std::ifstream binaryInFile;
		binaryInFile.open(binaryFilename, std::ios::in | std::ios::binary);
		if (!binaryInFile.good())
		{
			std::ifstream inFile;
			inFile.open(filename);

			if (!inFile.good())
			{
				return nullptr;
			}
			else
			{
				//Vectors to store the vertex positions, normals and texture coordinates. Need to use vectors since they're resizeable and we have
				//no way of knowing ahead of time how large these meshes will be
				std::vector<DirectX::XMFLOAT3> verts;
				std::vector<DirectX::XMFLOAT3> normals;
				std::vector<DirectX::XMFLOAT2> texCoords;

				//DirectX uses 1 index buffer, OBJ is optimized for storage and not rendering and so uses 3 smaller index buffers.....great...
				//We'll have to merge this into 1 index buffer which we'll do after loading in all of the required data.
				std::vector<unsigned int> vertIndices;
				std::vector<unsigned int> normalIndices;
				std::vector<unsigned int> textureIndices;

				std::string input;

				DirectX::XMFLOAT3 vert;
				DirectX::XMFLOAT2 texCoord;
				DirectX::XMFLOAT3 normal;
				unsigned int vInd[3]; //indices for the vertex position
				unsigned int tInd[3]; //indices for the texture coordinate
				unsigned int nInd[3]; //indices for the normal
				std::string beforeFirstSlash;
				std::string afterFirstSlash;
				std::string afterSecondSlash;

				int count = 0;
				while (!inFile.eof()) //While we have yet to reach the end of the file...
				{
					inFile >> input; //Get the next input from the file

					//Check what type of input it was, we are only interested in vertex positions, texture coordinates, normals and indices, nothing else
					if (input.compare("v") == 0) //Vertex position
					{
						inFile >> vert.x;
						inFile >> vert.y;
						inFile >> vert.z;

						verts.push_back(vert);
					}
					else if (input.compare("vt") == 0) //Texture coordinate
					{
						inFile >> texCoord.x;
						inFile >> texCoord.y;

						if (invertTexCoords) texCoord.y = 1.0f - texCoord.y;

						texCoords.push_back(texCoord);
					}
					else if (input.compare("vn") == 0) //Normal
					{
						inFile >> normal.x;
						inFile >> normal.y;
						inFile >> normal.z;

						normals.push_back(normal);
					}
					else if (input.compare("f") == 0) //Face
					{
						for (int i = 0; i < 3; ++i)
						{
							inFile >> input;
							int slash = input.find("/"); //Find first forward slash
							int secondSlash = input.find("/", slash + 1); //Find second forward slash

							//Extract from string
							beforeFirstSlash = input.substr(0, slash); //The vertex position index
							afterFirstSlash = input.substr(slash + 1, secondSlash - slash - 1); //The texture coordinate index
							afterSecondSlash = input.substr(secondSlash + 1); //The normal index

							//Parse into int
							vInd[i] = (unsigned int)atoi(beforeFirstSlash.c_str()); //atoi = "ASCII to int"
							tInd[i] = (unsigned int)atoi(afterFirstSlash.c_str());
							nInd[i] = (unsigned int)atoi(afterSecondSlash.c_str());
						}

						//Place into vectors
						for (int i = 0; i < 3; ++i)
						{
							vertIndices.push_back(vInd[i] - 1);		//Minus 1 from each as these as OBJ indexes start from 1 whereas C++ arrays start from 0
							textureIndices.push_back(tInd[i] - 1);	//which is really annoying. Apart from Lua and SQL, there's not much else that has indexing 
							normalIndices.push_back(nInd[i] - 1);	//starting at 1. So many more languages index from 0, the .OBJ people screwed up there.
						}
					}

				}
				
				inFile.close(); //Finished with input file now, all the data we need has now been loaded in

				//Get vectors to be of same size, ready for singular indexing
				std::vector<DirectX::XMFLOAT3> expandedVertices;
				std::vector<DirectX::XMFLOAT3> expandedNormals;
				std::vector<DirectX::XMFLOAT2> expandedTexCoords;
				unsigned int numIndices = vertIndices.size();
				for (unsigned int i = 0; i < numIndices; i++)
				{
					expandedVertices.push_back(verts[vertIndices[i]]);
					expandedTexCoords.push_back(texCoords[textureIndices[i]]);
					expandedNormals.push_back(normals[normalIndices[i]]);
				}

				//Now to (finally) form the final vertex, texture coord, normal list and single index buffer using the above expanded vectors
				std::vector<unsigned int> meshIndices;
				meshIndices.reserve(numIndices);
				std::vector<DirectX::XMFLOAT3> meshVertices;
				meshVertices.reserve(expandedVertices.size());
				std::vector<DirectX::XMFLOAT3> meshNormals;
				meshNormals.reserve(expandedNormals.size());
				std::vector<DirectX::XMFLOAT2> meshTexCoords;
				meshTexCoords.reserve(expandedTexCoords.size());

				CreateIndices(expandedVertices, expandedTexCoords, expandedNormals, meshIndices, meshVertices, meshTexCoords, meshNormals);

				MeshData meshData;

				//Turn data from vector form to arrays
				SimpleVertex* finalVerts = new SimpleVertex[meshVertices.size()];
				unsigned int numMeshVertices = meshVertices.size();
				for (unsigned int i = 0; i < numMeshVertices; ++i)
				{
					finalVerts[i].Position = meshVertices[i];
					finalVerts[i].Normal = meshNormals[i];
					finalVerts[i].TexCoord = meshTexCoords[i];
				}

				ComplexVertex* finalComplexVertex = new ComplexVertex[numMeshVertices];
				for (int i = 0; i < numMeshVertices; i++)
				{
					//ComplexVertex newVertex = ComplexVertex(finalVerts, i);
					finalComplexVertex[i].Position = meshVertices[i];
					finalComplexVertex[i].Normal = meshNormals[i];
					finalComplexVertex[i].TexCoord = meshTexCoords[i];

				}



				//Put data into vertex and index buffers, then pass the relevant data to the MeshData object.
				//The rest of the code will hopefully look familiar to you, as it's similar to whats in your InitVertexBuffer and InitIndexBuffer methods
				Microsoft::WRL::ComPtr<ID3D11Buffer> vertexBuffer;

				D3D11_BUFFER_DESC bd;
				ZeroMemory(&bd, sizeof(bd));
				bd.Usage = D3D11_USAGE_DEFAULT;
				bd.ByteWidth = sizeof(ComplexVertex) * meshVertices.size();
				bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
				bd.CPUAccessFlags = 0;

				D3D11_SUBRESOURCE_DATA InitData;
				ZeroMemory(&InitData, sizeof(InitData));
				InitData.pSysMem = finalComplexVertex;

				_pd3dDevice->CreateBuffer(&bd, &InitData, vertexBuffer.GetAddressOf());

				meshData.VertexBuffer = vertexBuffer;
				meshData.VBOffset = 0;
				meshData.VBStride = sizeof(ComplexVertex);

				unsigned int* indicesArray = new unsigned int[meshIndices.size()];
				unsigned int numMeshIndices = meshIndices.size();
				for (unsigned int i = 0; i < numMeshIndices; ++i)
				{
					indicesArray[i] = meshIndices[i];
				}

				//Output data into binary file, the next time you run this function, the binary file will exist and will load that instead which is much quicker than parsing into vectors
				std::ofstream outbin(binaryFilename.c_str(), std::ios::out | std::ios::binary);

				outbin.write((char*)&numMeshVertices, sizeof(unsigned int));
				outbin.write((char*)&numMeshIndices, sizeof(unsigned int));
				outbin.write((char*)finalVerts, sizeof(SimpleVertex) * numMeshVertices);
				outbin.write((char*)indicesArray, sizeof(unsigned int) * numMeshIndices);
				outbin.close();

				
				Microsoft::WRL::ComPtr<ID3D11Buffer> indexBuffer;

				ZeroMemory(&bd, sizeof(bd));
				bd.Usage = D3D11_USAGE_DEFAULT;
				bd.ByteWidth = sizeof(unsigned int) * meshIndices.size();
				bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
				bd.CPUAccessFlags = 0;

				ZeroMemory(&InitData, sizeof(InitData));
				InitData.pSysMem = indicesArray;
				_pd3dDevice->CreateBuffer(&bd, &InitData, indexBuffer.GetAddressOf());

				meshData.IndexCount = meshIndices.size();
				meshData.IndexBuffer = indexBuffer;

				//This data has now been sent over to the GPU so we can delete this CPU-side stuff
				delete[] indicesArray;
				delete[] finalComplexVertex;
				delete[] finalVerts;

				NewMeshUniqueObject(filename, meshData);
				return &LoadedMesh[filename].meshData;
			}
		}
		else
		{
			MeshData meshData;
			unsigned int numVertices;
			unsigned int numIndices;

			//Read in array sizes
			binaryInFile.read((char*)&numVertices, sizeof(unsigned int));
			binaryInFile.read((char*)&numIndices, sizeof(unsigned int));

			//Read in data from binary file
			SimpleVertex* finalVerts = new SimpleVertex[numVertices];
			unsigned int* indices = new unsigned int[numIndices];
			binaryInFile.read((char*)finalVerts, sizeof(SimpleVertex) * numVertices);
			binaryInFile.read((char*)indices, sizeof(unsigned int) * numIndices);


			ComplexVertex* finalComplexVertex = new ComplexVertex[numVertices];
			for (int i = 0; i < numVertices; i++)
			{
				ComplexVertex newVertex = ComplexVertex(finalVerts, i);
				finalComplexVertex[i] = newVertex;
			}



			//Put data into vertex and index buffers, then pass the relevant data to the MeshData object.
			//The rest of the code will hopefully look familiar to you, as it's similar to whats in your InitVertexBuffer and InitIndexBuffer methods
			Microsoft::WRL::ComPtr<ID3D11Buffer> vertexBuffer;

			D3D11_BUFFER_DESC bd;
			ZeroMemory(&bd, sizeof(bd));
			bd.Usage = D3D11_USAGE_DEFAULT;
			bd.ByteWidth = sizeof(ComplexVertex) * numVertices;
			bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
			bd.CPUAccessFlags = 0;

			D3D11_SUBRESOURCE_DATA InitData;
			ZeroMemory(&InitData, sizeof(InitData));
			InitData.pSysMem = finalComplexVertex;

			_pd3dDevice->CreateBuffer(&bd, &InitData, vertexBuffer.GetAddressOf());

			meshData.VertexBuffer = vertexBuffer;
			meshData.VBOffset = 0;
			meshData.VBStride = sizeof(ComplexVertex);

			Microsoft::WRL::ComPtr<ID3D11Buffer> indexBuffer;

			ZeroMemory(&bd, sizeof(bd));
			bd.Usage = D3D11_USAGE_DEFAULT;
			bd.ByteWidth = sizeof(unsigned int) * numIndices;
			bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
			bd.CPUAccessFlags = 0;

			ZeroMemory(&InitData, sizeof(InitData));
			InitData.pSysMem = indices;
			_pd3dDevice->CreateBuffer(&bd, &InitData, indexBuffer.GetAddressOf());

			meshData.IndexCount = numIndices;
			meshData.IndexBuffer = indexBuffer;

			//This data has now been sent over to the GPU so we can delete this CPU-side stuff
			delete[] indices;
			delete[] finalVerts;
			delete[] finalComplexVertex;

			NewMeshUniqueObject(filename, meshData);
			return &LoadedMesh[filename].meshData;
		}
	}
}


