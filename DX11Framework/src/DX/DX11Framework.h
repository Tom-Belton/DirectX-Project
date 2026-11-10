#pragma once

#include "Objects/MeshHandler.h"
#include "Objects/GameObject.h"
#include "Objects/Camera.h"
#include "Objects/TerrainGen.h"

#include <windows.h>
#include <d3d11_4.h>
#include <d3dcompiler.h>
#include <wrl.h>
#include <string>
#include "Objects/Skybox.h"

constexpr int LADDER_COUNT = 500;
class DX11Framework
{

private:

	int _WindowWidth = 1280;
	int _WindowHeight = 768;

	int _bufferCount = 2;
	MeshData TerrainGrid = {};

	Object::Camera* Camera;

	Handler::Mesh::ObjectHandler* ObjectHandler = nullptr;

	Object::GameObject* Terrain = nullptr;
	Object::GameObject* Cube1 = nullptr;
	Object::GameObject* Cube2 = nullptr;

	Object::GameObject* Ladder[LADDER_COUNT];

	Object::Skybox* Skybox = nullptr;
#

	Microsoft::WRL::ComPtr<ID3D11DeviceContext> _immediateContext;
	Microsoft::WRL::ComPtr<ID3D11Device> _device;
	Microsoft::WRL::ComPtr<IDXGIDevice> _dxgiDevice;
	Microsoft::WRL::ComPtr<IDXGIFactory2> _dxgiFactory;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> _frameBufferView;
	Microsoft::WRL::ComPtr<IDXGISwapChain1> _swapChain;
	D3D11_VIEWPORT _viewport;

	Microsoft::WRL::ComPtr<ID3D11DepthStencilView> _depthStencilView;


	Microsoft::WRL::ComPtr<ID3D11RasterizerState> _rasterizerState;
	Microsoft::WRL::ComPtr<ID3D11RasterizerState> _wireframeState;
	
	Microsoft::WRL::ComPtr<ID3D11Buffer> _vertexBuffer;
	Microsoft::WRL::ComPtr<ID3D11Buffer> _indexBuffer;

	Microsoft::WRL::ComPtr<ID3D11InputLayout> _inputLayoutSimple;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> _pixelShaderSimple;
	Microsoft::WRL::ComPtr<ID3D11VertexShader> _vertexShaderSimple;

	Microsoft::WRL::ComPtr<ID3D11InputLayout> _inputLayoutCustom;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> _pixelShaderCustom;
	Microsoft::WRL::ComPtr<ID3D11VertexShader> _vertexShaderCustom;

	Microsoft::WRL::ComPtr<ID3D11InputLayout> _inputLayoutSkybox;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> _pixelShaderSkybox;
	Microsoft::WRL::ComPtr<ID3D11VertexShader> _vertexShaderSkybox;


	Microsoft::WRL::ComPtr<ID3D11SamplerState> _anisotropicSampler;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> _createTex;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> _defaultTex;



	float LoadTime = 0;

	float simpleCount = 0;
	float deltaTime = 0;
	float FPS = 0;

	float CameraMovementSpeed = 10.0f;



public:

	HWND _windowHandle;

	~DX11Framework();
	void Initialise(HINSTANCE hInstance, int nCmdShow);
	void CreateWindowHandle(HINSTANCE hInstance, int nCmdShow);
	void CreateD3DDevice();
	void CreateSwapChainAndFrameBuffer();

	void CreateZBuffer();

	void CompileShader(const std::wstring& fileName, const std::string& entryPoint, const std::string& profile, Microsoft::WRL::ComPtr<ID3DBlob>& shaderBlob) const;
	void InitShadersAndInputLayout();
	void InitVertexIndexBuffers();
	void InitPipelineVariables();
	void InitRunTimeData();
	void InitImGui();



	

	LRESULT HandleMessage(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

	void Update();
	void Draw();
	void SetUpUI() const;
	void RenderUI();
};