#include "MeshHandler.h"

#include <vector>
#include "../Util.h"

namespace Handler
{
	namespace Mesh
	{

		std::vector<MeshInfo*> DrawList = {};

		void CreateObject(MeshInfo*& OutData, Microsoft::WRL::ComPtr<ID3D11Device>& device, SimpleVertex vertexData[], WORD indexData[], int vertexSize, int indexSize)
		{
			// vertex data and index data are pointes!
			OutData = new MeshInfo{};

			D3D11_BUFFER_DESC vertexBufferDesc = {};
			vertexBufferDesc.ByteWidth = sizeof(SimpleVertex) * vertexSize;
			vertexBufferDesc.Usage = D3D11_USAGE_IMMUTABLE;
			vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

			D3D11_SUBRESOURCE_DATA formatedVertexData = { vertexData };
			ThrowOnFail(device->CreateBuffer(&vertexBufferDesc, &formatedVertexData, OutData->VertexBuffer.GetAddressOf()));

			D3D11_BUFFER_DESC indexBufferDesc = {};
			indexBufferDesc.ByteWidth = sizeof(WORD) * indexSize;
			indexBufferDesc.Usage = D3D11_USAGE_IMMUTABLE;
			indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

			D3D11_SUBRESOURCE_DATA formatedIndexData = { indexData };
			ThrowOnFail(device->CreateBuffer(&indexBufferDesc, &formatedIndexData, OutData->IndexBuffer.GetAddressOf()));
			OutData->IndexSize = indexSize;

		}

		void AddToDraw(MeshInfo* data) { DrawList.push_back(data); }

		void DrawAll(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext)
		{
			for (DrawData* data : DrawList)
			{
				// Checks if the index is less than or equal to zero
				// If it is there is no reason to attempt rendering
				if (data->IndexSize <= 0) { continue; }

				// Sets the buffers
				deviceContext->IASetVertexBuffers(0, 1, data->VertexBuffer.GetAddressOf(), &SIMPLE_VERTEX_STRIDE, &SIMPLE_VERTEX_OFFSET);
				deviceContext->IASetIndexBuffer(data->IndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);

				// Sets the shaders
				deviceContext->VSSetShader(data->VertexShader.Get(), nullptr, 0);
				deviceContext->PSSetShader(data->PixelShader.Get(), nullptr, 0);

				// Draws to screen
				deviceContext->DrawIndexed(data->IndexSize, 0, 0);
			}

		}
	}
}
