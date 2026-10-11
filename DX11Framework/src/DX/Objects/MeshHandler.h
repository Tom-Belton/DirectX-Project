#pragma once

#include "Mesh.h"
#include "HandlerCore.h"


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
		

		
		constexpr UINT SIMPLE_VERTEX_STRIDE = { sizeof(Object::SimpleVertex) };
		constexpr UINT SIMPLE_VERTEX_OFFSET = 0;

		class ObjectHandler : public HandlerCore
		{
			
		public:
			ObjectHandler();

			void AddObject(Object::Mesh* toAdd);
			void RemoveObject(Object::Mesh* toRemove);

			void InitConstantBuffer(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Microsoft::WRL::ComPtr<ID3D11Device>& device);

			void AddToDraw(Object::Mesh* data);
			void DrawAll(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Camera& camera);

		private:

			std::vector<Object::Mesh*> DrawList = {};

			void Draw(Object::Mesh* mesh, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, Camera& camera);

		};
		


	}
}