#pragma once

#include "GameObject.h"
#include "HandlerCore.h"
#include "Camera.h"
#include "Skybox.h"

#include <DirectXMath.h>
#include <d3d11_4.h>
#include <wrl.h>



namespace Handler 
{
	namespace Mesh
	{

		struct Camera
		{
			DirectX::XMFLOAT4X4 View;
			DirectX::XMFLOAT4X4 Projection;
		};
		
		class ObjectHandler : public HandlerCore
		{
			
		public:
			ObjectHandler();

			void AddObject(Object::GameObject* toAdd);
			void RemoveObject(Object::GameObject* toRemove);

			void SetSkybox(Object::Skybox* newSkybox);
			void RemoveSkybox();

			void InitConstantBuffer(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Microsoft::WRL::ComPtr<ID3D11Device>& device);

			void AddToDraw(Object::GameObject* data);
			void DrawAll(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Microsoft::WRL::ComPtr<ID3D11SamplerState> sampler, Microsoft::WRL::ComPtr<ID3D11RasterizerState> objectRasterizer, Object::Camera* camera);

		private:

			std::vector<Object::GameObject*> DrawList = {};
			Object::Skybox* m_Skybox = nullptr;

		};
		


	}
}