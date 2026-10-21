#include "MeshHandler.h"

#include <vector>
#include "../Util.h"

namespace Handler
{
	namespace Mesh
	{


		static Microsoft::WRL::ComPtr<ID3D11Buffer> ConstantBuffer = nullptr;

		
		static void SetMatrixLocation(Object::GameObject* data, Object::Camera* camera)
		{
			// Set up transform matrix
			// Store this frames data in constant buffer struct
			data->cbData.View = XMMatrixTranspose(XMLoadFloat4x4(camera->GetView()));
			data->cbData.Projection = XMMatrixTranspose(XMLoadFloat4x4(camera->GetProjection()));
			data->cbData.World = DirectX::XMMatrixTranspose(XMLoadFloat4x4(data->GetTransposePointer()));


			// Assignes color info
			// data->cbData._Material = data->DefaultMaterial;
			data->cbData._Light = data->DirectionalLight;
		}

		ObjectHandler::ObjectHandler()
		{
		}

		void ObjectHandler::AddObject(Object::GameObject* toAdd) { AddToHandlerList<Object::GameObject>(DrawList, toAdd); }

		void ObjectHandler::RemoveObject(Object::GameObject* toRemove) { RemoveFromHandlerList<Object::GameObject>(DrawList, toRemove); }

		void ObjectHandler::InitConstantBuffer(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Microsoft::WRL::ComPtr<ID3D11Device>& device)
		{

			D3D11_BUFFER_DESC constantBufferDesc = {};
			constantBufferDesc.ByteWidth = sizeof(Object::ConstantBufferData);
			constantBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
			constantBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
			constantBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

			ThrowOnFail(device->CreateBuffer(&constantBufferDesc, nullptr, ConstantBuffer.GetAddressOf()));

			deviceContext->VSSetConstantBuffers(0, 1, ConstantBuffer.GetAddressOf());
			deviceContext->PSSetConstantBuffers(0, 1, ConstantBuffer.GetAddressOf());	
		}

	

		void ObjectHandler::AddToDraw(Object::GameObject* data) { DrawList.push_back(data); }

		void ObjectHandler::DrawAll(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Microsoft::WRL::ComPtr<ID3D11SamplerState> sampler, Object::Camera* camera)
		{
			if (!ConstantBuffer) { return; }
			for (Object::GameObject* mesh : DrawList)
			{
				Object::DrawData data = mesh->GetDrawData();
				
				// Checks if the index is less than or equal to zero
				// If it is there is no reason to attempt rendering
				if (data.IndexSize <= 0) { return; }
				SetMatrixLocation(mesh, camera);

				//Write constant buffer mesh onto GPU
				D3D11_MAPPED_SUBRESOURCE mappedSubresource;
				deviceContext->Map(ConstantBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
				memcpy(mappedSubresource.pData, &mesh->cbData, sizeof(mesh->cbData));
				deviceContext->Unmap(ConstantBuffer.Get(), 0);

				deviceContext->VSSetConstantBuffers(0, 1, ConstantBuffer.GetAddressOf());

				// Sets the buffers
				deviceContext->IASetVertexBuffers(0, 1, data.meshData.VertexBuffer.GetAddressOf(), &SIMPLE_VERTEX_STRIDE, &SIMPLE_VERTEX_OFFSET);
				deviceContext->IASetIndexBuffer(data.meshData.IndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);



				// Sets the shaders
				deviceContext->IASetInputLayout(data.InputLayout.Get());
				deviceContext->VSSetShader(data.VertexShader.Get(), nullptr, 0);
				deviceContext->PSSetShader(data.FragmentShader.Get(), nullptr, 0);

				deviceContext->PSSetShaderResources(0, 3, mesh->DefaultMaterial.GetMaterials());

				deviceContext->PSSetSamplers(0, 1, sampler.GetAddressOf());

				// Draws to screen
				deviceContext->DrawIndexed(data.IndexSize, 0, 0);
			}

		}
		

		
}
}
