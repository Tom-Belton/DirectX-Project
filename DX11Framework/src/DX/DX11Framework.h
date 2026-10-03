#pragma once

#include "Objects/MeshHandler.h"

#include <windows.h>
#include <d3d11_4.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <wrl.h>
#include <string>
#include <array>


struct ConstantBuffer
{
	DirectX::XMMATRIX Projection;
	DirectX::XMMATRIX View;
	DirectX::XMMATRIX World;
};

class DX11Framework
{
	int _WindowWidth = 1280;
	int _WindowHeight = 768;


	Handler::Mesh::MeshInfo* Cube1 = nullptr;
	Handler::Mesh::MeshInfo* Cube2 = nullptr;

	Microsoft::WRL::ComPtr<ID3D11DeviceContext> _immediateContext;
	Microsoft::WRL::ComPtr<ID3D11Device> _device;
	Microsoft::WRL::ComPtr<IDXGIDevice> _dxgiDevice;
	Microsoft::WRL::ComPtr<IDXGIFactory2> _dxgiFactory;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> _frameBufferView;
	Microsoft::WRL::ComPtr<IDXGISwapChain1> _swapChain;
	D3D11_VIEWPORT _viewport;

	Microsoft::WRL::ComPtr<ID3D11RasterizerState> _rasterizerState;
	Microsoft::WRL::ComPtr<ID3D11RasterizerState> _wireframeState;
	Microsoft::WRL::ComPtr<ID3D11VertexShader> _vertexShader;
	Microsoft::WRL::ComPtr<ID3D11InputLayout> _inputLayout;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> _pixelShader;
	Microsoft::WRL::ComPtr<ID3D11Buffer> _constantBuffer;
	Microsoft::WRL::ComPtr<ID3D11Buffer> _vertexBuffer;
	Microsoft::WRL::ComPtr<ID3D11Buffer> _indexBuffer;

	HWND _windowHandle;

	DirectX::XMFLOAT4X4 _World;
	DirectX::XMFLOAT4X4 _View;
	DirectX::XMFLOAT4X4 _Projection;

	ConstantBuffer _cbData;

	float simpleCount = 0;
	float deltaTime = 0;

public:
	
	
	~DX11Framework();
	void Initialise(HINSTANCE hInstance, int nCmdShow);
	void CreateWindowHandle(HINSTANCE hInstance, int nCmdShow);
	void CreateD3DDevice();
	void CreateSwapChainAndFrameBuffer();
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