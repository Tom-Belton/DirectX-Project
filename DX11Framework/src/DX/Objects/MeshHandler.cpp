#include "MeshHandler.h"

#include <vector>
#include "../Util.h"

namespace Handler
{
	namespace Mesh
	{

		std::vector<MeshInfo*> DrawList = {};

		static Microsoft::WRL::ComPtr<ID3D11Buffer> ConstantBuffer = nullptr;

		void MeshInfo::UpdateWorldTranspose(DirectX::XMMATRIX parentMatrix)
		{
			// Move to gpu
			// Need to update the forward vectors
			
			// DirectX::XMMATRIX localTransform = DirectX::XMMatrixRotationRollPitchYaw(GetXYZ(MeshRotation)) * DirectX::XMMatrixTranslation(GetXYZ(LocalLocation));
			// DirectX::XMMATRIX worldTransform = localTransform * DirectX::XMMatrixTranslation(GetXYZ(WorldLocation));

			// DirectX::XMMATRIX location = DirectX::XMMatrixTranslation(GetXYZ(WorldLocation)) * DirectX::XMMatrixTranslation(GetXYZ(LocalLocation));
			// DirectX::XMStoreFloat4x4(&WorldTranspose, parentMatrix * worldTransform);

		}
		Location MeshInfo::GetWorldLocation() const { return WorldLocation; }
		void MeshInfo::SetWorldLocation(Location newLoc)
		{
			Location perantLoc = {};
			if (Parent) { perantLoc = Parent->GetLocalLocation() + Parent->GetLocalLocation(); }
			WorldLocation = newLoc + perantLoc;

			// Gets affected by the parent
			DirectX::XMFLOAT4X4 parentMatrix;
			DirectX::XMStoreFloat4x4(&parentMatrix, DirectX::XMMatrixIdentity());
			if (Parent) { parentMatrix = Parent->WorldTranspose; }
			//UpdateWorldTranspose(DirectX::XMLoadFloat4x4(&parentMatrix));
		}

		Location MeshInfo::GetLocalLocation() const { return LocalLocation; }
		void MeshInfo::SetLocalLocation(Location newLoc)
		{
			Location perantLoc = {};
			if (Parent) { perantLoc = Parent->GetLocalLocation() + Parent->GetLocalLocation(); }
			LocalLocation = newLoc + perantLoc;

			// Gets affected by the parent
			//DirectX::XMFLOAT4X4 parentMatrix;
			//DirectX::XMStoreFloat4x4(&parentMatrix, DirectX::XMMatrixIdentity());
			//if (Parent) { parentMatrix = Parent->WorldTranspose; }
			//UpdateWorldTranspose(DirectX::XMLoadFloat4x4(&parentMatrix));
		}

		Rotation MeshInfo::GetRotation() const { return MeshRotation; }
		void MeshInfo::SetRotation(Rotation newRot)
		{
			//Location perantLoc = {};
			//if (Parent) { perantLoc = Parent->GetLocalLocation() + Parent->GetLocalLocation(); }
			MeshRotation = newRot;

			// Gets affected by the parent
			//DirectX::XMFLOAT4X4 parentMatrix;
			//DirectX::XMStoreFloat4x4(&parentMatrix, DirectX::XMMatrixIdentity());
			
			// UpdateWorldTranspose(DirectX::XMLoadFloat4x4(&parentMatrix));
		}




		static void SetMatrixLocation(MeshInfo* data, Camera& camera)
		{
			// Set up transform matrix
			// Store this frames data in constant buffer struct
			data->cbData.View = XMMatrixTranspose(XMLoadFloat4x4(&camera.View));
			data->cbData.Projection = XMMatrixTranspose(XMLoadFloat4x4(&camera.Projection));
			data->cbData.World = DirectX::XMMatrixTranslation(GetXYZ(data->GetWorldLocation()));
			data->cbData.Local = DirectX::XMMatrixTranslation(GetXYZ(data->GetLocalLocation()));
			data->cbData.Rotation = DirectX::XMMatrixTranslation(GetXYZ(data->GetRotation()));

		}

		void InitConstantBuffer(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Microsoft::WRL::ComPtr<ID3D11Device>& device)
		{

			D3D11_BUFFER_DESC constantBufferDesc = {};
			constantBufferDesc.ByteWidth = sizeof(ConstantBufferData);
			constantBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
			constantBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
			constantBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

			ThrowOnFail(device->CreateBuffer(&constantBufferDesc, nullptr, ConstantBuffer.GetAddressOf()));

			deviceContext->VSSetConstantBuffers(0, 1, ConstantBuffer.GetAddressOf());
			deviceContext->PSSetConstantBuffers(0, 1, ConstantBuffer.GetAddressOf());	
		}

		void CreateObject(MeshInfo*& OutData, Microsoft::WRL::ComPtr<ID3D11Device>& device, SimpleVertex vertexData[], WORD indexData[], int vertexSize, int indexSize)
		{
			// vertex data and index data are pointes!
			OutData = new MeshInfo{};

			// Creates the vertex data
			D3D11_BUFFER_DESC vertexBufferDesc = {};
			vertexBufferDesc.ByteWidth = sizeof(SimpleVertex) * vertexSize;
			vertexBufferDesc.Usage = D3D11_USAGE_IMMUTABLE;
			vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

			D3D11_SUBRESOURCE_DATA formattedVertexData = { vertexData };
			// Creates the vertex buffer and gives it to the OutData
			ThrowOnFail(device->CreateBuffer(&vertexBufferDesc, &formattedVertexData, OutData->VertexBuffer.GetAddressOf()));

			// Creates the index data
			D3D11_BUFFER_DESC indexBufferDesc = {};
			indexBufferDesc.ByteWidth = sizeof(WORD) * indexSize;
			indexBufferDesc.Usage = D3D11_USAGE_IMMUTABLE;
			indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

			D3D11_SUBRESOURCE_DATA formattedIndexData = { indexData };
			// Creates the index buffer and gives it to the OutData
			ThrowOnFail(device->CreateBuffer(&indexBufferDesc, &formattedIndexData, OutData->IndexBuffer.GetAddressOf()));
			OutData->IndexSize = indexSize;

		}

		void AddToDraw(MeshInfo* data) { DrawList.push_back(data); }

		void Draw(MeshInfo* mesh, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Camera& camera)
		{
			// Checks if the index is less than or equal to zero
			// If it is there is no reason to attempt rendering
			if (mesh->IndexSize <= 0) { return; }
			SetMatrixLocation(mesh, camera);

			//Write constant buffer mesh onto GPU
			D3D11_MAPPED_SUBRESOURCE mappedSubresource;
			deviceContext->Map(ConstantBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
			memcpy(mappedSubresource.pData, &mesh->cbData, sizeof(mesh->cbData));
			deviceContext->Unmap(ConstantBuffer.Get(), 0);

			deviceContext->VSSetConstantBuffers(0, 1, ConstantBuffer.GetAddressOf());


			// Sets the buffers
			deviceContext->IASetVertexBuffers(0, 1, mesh->VertexBuffer.GetAddressOf(), &SIMPLE_VERTEX_STRIDE, &SIMPLE_VERTEX_OFFSET);
			deviceContext->IASetIndexBuffer(mesh->IndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);

			// Sets the shaders
			deviceContext->VSSetShader(mesh->VertexShader.Get(), nullptr, 0);
			deviceContext->PSSetShader(mesh->PixelShader.Get(), nullptr, 0);

			// Draws to screen
			deviceContext->DrawIndexed(mesh->IndexSize, 0, 0);
		}

		void DrawAll(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Camera& camera)
		{
			if (!ConstantBuffer) { return; }
			for (MeshInfo* data : DrawList)
			{
				Draw(data, deviceContext, camera);
			}

		}
		

		
}
}
