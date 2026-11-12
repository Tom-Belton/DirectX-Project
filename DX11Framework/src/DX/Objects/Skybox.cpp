#include "Skybox.h"

#include "Loaders/TextureLoader.h"
#include "Loaders/OBJLoader.h"
#include <d3d11_4.h>
#include "../../Util.h"

namespace Object
{
    Microsoft::WRL::ComPtr<ID3D11DepthStencilState> Skybox::SkyboxStencil = nullptr;
    Microsoft::WRL::ComPtr<ID3D11RasterizerState> Skybox::SkyboxRasterizerState = nullptr;


	Skybox::Skybox(Microsoft::WRL::ComPtr<ID3D11Device>& device, Microsoft::WRL::ComPtr<ID3D11DeviceContext>& deviceContext, const wchar_t* assetFile, Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader, Microsoft::WRL::ComPtr<ID3D11InputLayout> inputLayout, Microsoft::WRL::ComPtr<ID3D11PixelShader> pixelShader)
	{
        m_Mesh = OBJLoader::Load("Assets/Objects/cube.obj", device, true);
        BoxTexture = TextureLoader::LoadTexture(device, deviceContext, assetFile);

        // Sets shaders
		VertexShader = vertexShader;
		InputLayout = inputLayout;
        FragmentShader = pixelShader;


        if (!SkyboxStencil)
        {
            // Creates the depthstencel
            D3D11_DEPTH_STENCIL_DESC depthSkyboxdesc = {};
            depthSkyboxdesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
            depthSkyboxdesc.DepthEnable = true;
            depthSkyboxdesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;

            device->CreateDepthStencilState(&depthSkyboxdesc, SkyboxStencil.GetAddressOf());
        }
        if (!SkyboxRasterizerState)
        {
            // Sky box rasterizer needs a different state because it needs backface culling
            D3D11_RASTERIZER_DESC rasterizerState = {};
            rasterizerState.CullMode = D3D11_CULL_BACK;
            rasterizerState.FillMode = D3D11_FILL_SOLID;
            rasterizerState.DepthClipEnable = true;
            rasterizerState.FrontCounterClockwise = true;

            ThrowOnFail(device->CreateRasterizerState(&rasterizerState, SkyboxRasterizerState.ReleaseAndGetAddressOf()));
        }

	}
}

