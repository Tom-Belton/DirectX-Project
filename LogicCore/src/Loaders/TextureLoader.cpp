#include "TextureLoader.h"
#include "DDSTextureLoader.h"
#include <map>

namespace TextureLoader
{
	struct StoredMeshInfo
	{
		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> ShaderImage;
		int numInstances = 0;
	};

	static std::map<const wchar_t*, StoredMeshInfo> LoadedTextures = {};

	static void NewMeshUniqueObject(const wchar_t* filePath, Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> shaderImage)
	{
		// 1 because there is one object using it
		StoredMeshInfo newInfo{ shaderImage, 1 };
		LoadedTextures.insert({ filePath, newInfo });
	}

	static Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> GiveMeshToObject(const wchar_t* key)
	{
		std::map<const wchar_t*, StoredMeshInfo>::iterator mesh = LoadedTextures.find(key);
		if (mesh == LoadedTextures.end()) { return nullptr; }
		LoadedTextures[key].numInstances++;
		return LoadedTextures[key].ShaderImage;

	}
	void Unload(const wchar_t* filepath)
	{
		std::map<const wchar_t*, StoredMeshInfo>::iterator mesh = LoadedTextures.find(filepath);
		if (mesh == LoadedTextures.end()) { return; }
		LoadedTextures[filepath].numInstances--;

		// If now instance uses it
		if (LoadedTextures[filepath].numInstances > 0) { return; }
		LoadedTextures.erase(filepath);

	}

	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> LoadTexture(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile)
	{
		if (Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> existingTexture = GiveMeshToObject(assetFile)) { return existingTexture; }


		Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> texture;
		DirectX::CreateDDSTextureFromFile(device.Get(), deviceContext.Get(), assetFile, nullptr, texture.GetAddressOf());
		NewMeshUniqueObject(assetFile, texture);

		return LoadedTextures[assetFile].ShaderImage;
	}
}


