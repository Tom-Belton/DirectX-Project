#include "MeshHandler.h"

#include <vector>
#include "../../Util.h"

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


			// Assigns color info
			// data->cbData._Material = data->DefaultMaterial;
			data->cbData._Light = data->DirectionalLight;
		}

		ObjectHandler::ObjectHandler()
		{
		}

		void ObjectHandler::AddObject(Object::GameObject* toAdd) { AddToHandlerList<Object::GameObject>(DrawList, toAdd); }

		void ObjectHandler::RemoveObject(Object::GameObject* toRemove) { RemoveFromHandlerList<Object::GameObject>(DrawList, toRemove); }

		void ObjectHandler::SetSkybox(Object::Skybox* newSkybox) { m_Skybox = newSkybox; }

		void ObjectHandler::RemoveSkybox() { m_Skybox = nullptr; }

		void ObjectHandler::InitConstantBuffer(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Microsoft::WRL::ComPtr<ID3D11Device>& device)
		{
			// Constant buffer values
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

		void ObjectHandler::DrawAll(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Microsoft::WRL::ComPtr<ID3D11SamplerState> sampler, Microsoft::WRL::ComPtr<ID3D11RasterizerState> objectRasterizer, Object::Camera* camera)
		{
			if (!ConstantBuffer) { return; }
			// Sets it to the object rasterizer, for back face culling
			deviceContext->RSSetState(objectRasterizer.Get());

			for (Object::GameObject* GameObject : DrawList)
			{
				Object::DrawData mesh = GameObject->GetDrawData();
				
				// Checks if the index is less than or equal to zero
				// If it is there is no reason to attempt rendering
				if (mesh.meshData->IndexCount <= 0) { return; }
				SetMatrixLocation(GameObject, camera);

				//Write constant buffer mesh onto GPU
				D3D11_MAPPED_SUBRESOURCE mappedSubresource;
				deviceContext->Map(ConstantBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
				memcpy(mappedSubresource.pData, &GameObject->cbData, sizeof(GameObject->cbData));
				deviceContext->Unmap(ConstantBuffer.Get(), 0);

				deviceContext->VSSetConstantBuffers(0, 1, ConstantBuffer.GetAddressOf());

				// Sets the buffers
				deviceContext->IASetVertexBuffers(0, 1, mesh.meshData->VertexBuffer.GetAddressOf(), &mesh.meshData->VBStride, &mesh.meshData->VBOffset);
				deviceContext->IASetIndexBuffer(mesh.meshData->IndexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);



				// Sets the shaders
				deviceContext->IASetInputLayout(mesh.InputLayout.Get());
				deviceContext->VSSetShader(mesh.VertexShader.Get(), nullptr, 0);
				deviceContext->GSSetShader(mesh.GeometryShader.Get(), nullptr, 0);
				deviceContext->PSSetShader(mesh.FragmentShader.Get(), nullptr, 0);

				deviceContext->PSSetShaderResources(0, 3, GameObject->DefaultMaterial.GetMaterials());

				deviceContext->PSSetSamplers(0, 1, sampler.GetAddressOf());

				// Draws to screen
				deviceContext->DrawIndexed(mesh.meshData->IndexCount, 0, 0);
			}

			

			if (!m_Skybox) { return; }
			Object::ConstantBufferData skyBoxBufferdata{};
			skyBoxBufferdata.View = XMMatrixTranspose(XMLoadFloat4x4(camera->GetView()));
			skyBoxBufferdata.Projection = XMMatrixTranspose(XMLoadFloat4x4(camera->GetProjection()));
			skyBoxBufferdata.World = DirectX::XMMatrixTranspose(DirectX::XMMatrixIdentity());

			// Applys the stencel
			deviceContext->OMSetDepthStencilState(m_Skybox->SkyboxStencil.Get(), 0);
			// Applies the skybox rasterizer, for front face culling
			deviceContext->RSSetState(m_Skybox->SkyboxRasterizerState.Get());

			// Set const buffer
			D3D11_MAPPED_SUBRESOURCE mappedSubresource;
			deviceContext->Map(ConstantBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedSubresource);
			memcpy(mappedSubresource.pData, &skyBoxBufferdata, sizeof(skyBoxBufferdata));
			deviceContext->Unmap(ConstantBuffer.Get(), 0);

			deviceContext->VSSetConstantBuffers(0, 1, ConstantBuffer.GetAddressOf());

			// Sets the buffers
			deviceContext->IASetVertexBuffers(0, 1, m_Skybox->m_Mesh->VertexBuffer.GetAddressOf(), &m_Skybox->m_Mesh->VBStride, &m_Skybox->m_Mesh->VBOffset);
			deviceContext->IASetIndexBuffer(m_Skybox->m_Mesh->IndexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);


			// Sets the shaders
			deviceContext->IASetInputLayout(m_Skybox->InputLayout.Get());
			deviceContext->VSSetShader(m_Skybox->VertexShader.Get(), nullptr, 0);
			deviceContext->PSSetShader(m_Skybox->FragmentShader.Get(), nullptr, 0);

			deviceContext->PSSetShaderResources(0, 1, m_Skybox->BoxTexture.GetAddressOf());

			deviceContext->PSSetSamplers(0, 1, sampler.GetAddressOf());
			deviceContext->DrawIndexed(m_Skybox->m_Mesh->IndexCount, 0, 0);

		}
		

		
}
}
