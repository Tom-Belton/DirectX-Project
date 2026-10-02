#include "ObjectHandler.h"

#include <vector>

namespace Handler
{
	namespace Object
	{

		std::vector<DrawData> drawList = {};

		void CreateObject(SimpleVertex* vertex, WORD* indexData)
		{
		}

		void AddToDraw(DrawData data) { drawList.push_back(data); }

		void DrawAll(Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext)
		{
			for (DrawData data : drawList)
			{

				if (data.IndexSize < 0) { continue; }

				deviceContext->IASetVertexBuffers(0, 1, data.VertexBuffer.GetAddressOf(), &SIMPLE_VERTEX_STRIDE, &SIMPLE_VERTEX_OFFSET);
				deviceContext->IASetIndexBuffer(data.IndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);

				deviceContext->VSSetShader(data.VertexShader.Get(), nullptr, 0);
				deviceContext->PSSetShader(data.PixelShader.Get(), nullptr, 0);

				deviceContext->DrawIndexed(data.IndexSize, 0, 0);
			}

		}
	}
}
