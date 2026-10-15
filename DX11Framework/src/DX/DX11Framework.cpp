#include "DX11Framework.h"

#include <cmath>
#include "Util.h"
#include "IMGUI/imgui.h"
#include "IMGUI/imgui_impl_dx11.h"
#include "InputManager.h"

#include "DDSTextureLoader.h"

#define ArraySize(A) sizeof(A) / sizeof(A[0])


LRESULT DX11Framework::HandleMessage(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) 
{
    switch (message)
    {
    case WM_KEYDOWN:
        OnKeyDown(lParam);
        return 0;

    case WM_KEYUP:
        OnKeyUp(lParam);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    // Handle any messages the switch statement didn't.
    return DefWindowProc(hWnd, message, wParam, lParam);
}

void DX11Framework::Initialise(HINSTANCE hInstance, int nShowCmd)
{
    ObjectHandler = new Handler::Mesh::ObjectHandler();

    CreateWindowHandle(hInstance, nShowCmd);
    CreateD3DDevice();
    CreateSwapChainAndFrameBuffer();
    CreateZBuffer();
    InitShadersAndInputLayout();
    InitVertexIndexBuffers();
    InitImGui();
    InitPipelineVariables();
    InitRunTimeData();
}

void DX11Framework::CreateWindowHandle(HINSTANCE hInstance, int nCmdShow)
{
    const wchar_t* windowName  = L"DX11Framework";

    WNDCLASSW wndClass;
    wndClass.style = 0;
    wndClass.lpfnWndProc = WndProc;
    wndClass.cbClsExtra = 0;
    wndClass.cbWndExtra = 0;
    wndClass.hInstance = 0;
    wndClass.hIcon = 0;
    wndClass.hCursor = 0;
    wndClass.hbrBackground = 0;
    wndClass.lpszMenuName = 0;
    wndClass.lpszClassName = windowName;

    RegisterClassW(&wndClass);

    _windowHandle = CreateWindowExW(0, windowName, windowName, WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, 
        _WindowWidth, _WindowHeight, nullptr, nullptr, hInstance, this);

}

void DX11Framework::CreateD3DDevice()
{
    ThrowOnFail(CreateDXGIFactory1(IID_PPV_ARGS(&_dxgiFactory)));

    constexpr D3D_FEATURE_LEVEL deviceFeatureLevel = D3D_FEATURE_LEVEL::D3D_FEATURE_LEVEL_11_0;

    DWORD createDeviceFlags = 0;
#ifdef _DEBUG
    // If we're building for Debug, contain device warnings and errors
    // These are output to the visual studio console
    createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

    ThrowOnFail(D3D11CreateDevice(nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT | createDeviceFlags,
        &deviceFeatureLevel,
        1,
        D3D11_SDK_VERSION,
        _device.GetAddressOf(),
        nullptr,
        _immediateContext.GetAddressOf()));
}

void DX11Framework::CreateSwapChainAndFrameBuffer()
{
    DXGI_SWAP_CHAIN_DESC1 swapChainDesc;
    swapChainDesc.Width = _WindowWidth; // Defer to WindowWidth
    swapChainDesc.Height = _WindowHeight; // Defer to WindowHeight
    swapChainDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    swapChainDesc.SampleDesc.Count = 1;
    swapChainDesc.SampleDesc.Quality = 0;
    swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.BufferCount = _bufferCount;
    swapChainDesc.Scaling = DXGI_SCALING_STRETCH;
    swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    swapChainDesc.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;
    swapChainDesc.Flags = 0;

    ThrowOnFail(_dxgiFactory->CreateSwapChainForHwnd(_device.Get(), _windowHandle, &swapChainDesc, nullptr, nullptr, _swapChain.GetAddressOf()));

    ///////////////////////////////////////////////////////////////////////////////////////////////

    Microsoft::WRL::ComPtr<ID3D11Texture2D> frameBuffer = nullptr;

    ThrowOnFail(_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), &frameBuffer));

    D3D11_RENDER_TARGET_VIEW_DESC framebufferDesc = {};
    framebufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    framebufferDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;

    ThrowOnFail(_device->CreateRenderTargetView(frameBuffer.Get(), &framebufferDesc, _frameBufferView.GetAddressOf()));

}

void DX11Framework::CreateZBuffer()
{
    D3D11_DEPTH_STENCIL_DESC dsDesc = {};
    dsDesc.DepthEnable = TRUE;
    dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    dsDesc.DepthFunc = D3D11_COMPARISON_LESS;

    // Creates the depth stencial state
    Microsoft::WRL::ComPtr<ID3D11DepthStencilState> pDSState;
    ThrowOnFail(_device->CreateDepthStencilState(&dsDesc, &pDSState));

    _immediateContext->OMSetDepthStencilState(pDSState.Get(), 1);

    // Depth texture
    Microsoft::WRL::ComPtr<ID3D11Texture2D> pDepthStencil;
    D3D11_TEXTURE2D_DESC descDepth = {};
    descDepth.Width = _WindowWidth;
    descDepth.Height = _WindowHeight;
    descDepth.MipLevels = 1;
    descDepth.ArraySize = 1;
    descDepth.Format = DXGI_FORMAT_D32_FLOAT; // For the depth values (D32)
    // Anti-alising
    descDepth.SampleDesc.Count = 1;
    descDepth.SampleDesc.Quality = 0;
    descDepth.Usage = D3D11_USAGE_DEFAULT;
    descDepth.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    ThrowOnFail(_device->CreateTexture2D(&descDepth, nullptr, &pDepthStencil));
    

    D3D11_DEPTH_STENCIL_VIEW_DESC descDSV = {};
    descDSV.Format = DXGI_FORMAT_D32_FLOAT;
    descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    descDSV.Texture2D.MipSlice = 0;

    ThrowOnFail(_device->CreateDepthStencilView(pDepthStencil.Get(), &descDSV, _depthStencilView.GetAddressOf()));



}

void DX11Framework::CompileShader(const std::wstring& fileName, const std::string& entryPoint, const std::string& profile, Microsoft::WRL::ComPtr<ID3DBlob>& shaderBlob) const
{
    Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;

    DWORD dwShaderFlags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    // Set the D3DCOMPILE_DEBUG flag and D3DCOMPILE_SKIP_OPTIMIZATION
    // This means the shader runs slower, but debugging is easier
    // As optimizations will move/remove lines of code in the shader
    // https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dcompile-constants
    dwShaderFlags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

    HRESULT hr;
    hr = D3DCompileFromFile(fileName.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, entryPoint.c_str(), profile.c_str(), dwShaderFlags, 0, &shaderBlob, &errorBlob);
    if (FAILED(hr))
    {
        //Inspect msg or check VS Output to see compilation error
        std::string msg((char*)errorBlob->GetBufferPointer());
        OutputDebugStringA(msg.c_str());
        throw std::exception();
    }
}

void DX11Framework::InitShadersAndInputLayout()
{    
    Microsoft::WRL::ComPtr<ID3DBlob> vertexShaderBlob;

    CompileShader(L"Shaders/Vertex/SimpleShaders.hlsl", "main", "vs_5_0", vertexShaderBlob);
    ThrowOnFail(_device->CreateVertexShader(vertexShaderBlob->GetBufferPointer(), vertexShaderBlob->GetBufferSize(), nullptr, _vertexShaderSimple.GetAddressOf()));

    D3D11_INPUT_ELEMENT_DESC inputElementDescSimple[] =
    {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA,   0 },
        { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },

    };

    ThrowOnFail(_device->CreateInputLayout(inputElementDescSimple, ARRAYSIZE(inputElementDescSimple), vertexShaderBlob->GetBufferPointer(), vertexShaderBlob->GetBufferSize(), _inputLayoutSimple.GetAddressOf()));
    ///////////////////////////////////////////////////////////////////////////////////////////////

    Microsoft::WRL::ComPtr<ID3DBlob> pixelShaderBlob1;
    CompileShader(L"Shaders/Fragment/SimpleShaders.hlsl", "main", "ps_5_0", pixelShaderBlob1);

    ThrowOnFail(_device->CreatePixelShader(pixelShaderBlob1->GetBufferPointer(), pixelShaderBlob1->GetBufferSize(), nullptr, _pixelShaderSimple.GetAddressOf()));





    Microsoft::WRL::ComPtr<ID3DBlob> pixelShaderBlob2;
    Microsoft::WRL::ComPtr<ID3DBlob> vertexShaderCustom;

    CompileShader(L"Shaders/Vertex/CustomShaders.hlsl", "main", "vs_5_0", vertexShaderCustom);
    ThrowOnFail(_device->CreateVertexShader(vertexShaderCustom->GetBufferPointer(), vertexShaderCustom->GetBufferSize(), nullptr, _vertexShaderCustom.GetAddressOf()));

    D3D11_INPUT_ELEMENT_DESC inputElementDescCustom[] =
    {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA,   0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA,   0 },
    };

    ThrowOnFail(_device->CreateInputLayout(inputElementDescCustom, ARRAYSIZE(inputElementDescCustom), vertexShaderCustom->GetBufferPointer(), vertexShaderCustom->GetBufferSize(), _inputLayoutCustom.GetAddressOf()));
    ///////////////////////////////////////////////////////////////////////////////////////////////

    CompileShader(L"Shaders/Fragment/CustomShaders.hlsl", "main", "ps_5_0", pixelShaderBlob2);

    ThrowOnFail(_device->CreatePixelShader(pixelShaderBlob2->GetBufferPointer(), pixelShaderBlob2->GetBufferSize(), nullptr, _pixelShaderCustom.GetAddressOf()));
}

void DX11Framework::InitVertexIndexBuffers()
{
    Object::SimpleVertex VertexData[] = 
    {
        // Face One

        // Position                            // Normal (Perpendicular direction)      // UVs (Texcords)
       // --- Front Face (Normal pointing -Z) ---
        { DirectX::XMFLOAT3(-1.0f, -1.0f, -1.0f), DirectX::XMFLOAT3(0.0f, 0.0f, -1.0f), DirectX::XMFLOAT2(0.0f, 1.0f) }, // Bottom-Left
        { DirectX::XMFLOAT3(-1.0f,  1.0f, -1.0f), DirectX::XMFLOAT3(0.0f, 0.0f, -1.0f), DirectX::XMFLOAT2(0.0f, 0.0f) }, // Top-Left
        { DirectX::XMFLOAT3(1.0f,  1.0f, -1.0f), DirectX::XMFLOAT3(0.0f, 0.0f, -1.0f), DirectX::XMFLOAT2(1.0f, 0.0f) }, // Top-Right
        { DirectX::XMFLOAT3(1.0f, -1.0f, -1.0f), DirectX::XMFLOAT3(0.0f, 0.0f, -1.0f), DirectX::XMFLOAT2(1.0f, 1.0f) }, // Bottom-Right

        // --- Back Face (Normal pointing +Z) ---
        { DirectX::XMFLOAT3(1.0f, -1.0f,  1.0f), DirectX::XMFLOAT3(0.0f, 0.0f,  1.0f), DirectX::XMFLOAT2(0.0f, 1.0f) }, // Bottom-Right (relative to face)
        { DirectX::XMFLOAT3(1.0f,  1.0f,  1.0f), DirectX::XMFLOAT3(0.0f, 0.0f,  1.0f), DirectX::XMFLOAT2(0.0f, 0.0f) }, // Top-Right
        { DirectX::XMFLOAT3(-1.0f,  1.0f,  1.0f), DirectX::XMFLOAT3(0.0f, 0.0f,  1.0f), DirectX::XMFLOAT2(1.0f, 0.0f) }, // Top-Left
        { DirectX::XMFLOAT3(-1.0f, -1.0f,  1.0f), DirectX::XMFLOAT3(0.0f, 0.0f,  1.0f), DirectX::XMFLOAT2(1.0f, 1.0f) }, // Bottom-Left

        // --- Top Face (Normal pointing +Y) ---
        { DirectX::XMFLOAT3(-1.0f,  1.0f, -1.0f), DirectX::XMFLOAT3(0.0f, 1.0f,  0.0f), DirectX::XMFLOAT2(0.0f, 1.0f) },
        { DirectX::XMFLOAT3(-1.0f,  1.0f,  1.0f), DirectX::XMFLOAT3(0.0f, 1.0f,  0.0f), DirectX::XMFLOAT2(0.0f, 0.0f) },
        { DirectX::XMFLOAT3(1.0f,  1.0f,  1.0f), DirectX::XMFLOAT3(0.0f, 1.0f,  0.0f), DirectX::XMFLOAT2(1.0f, 0.0f) },
        { DirectX::XMFLOAT3(1.0f,  1.0f, -1.0f), DirectX::XMFLOAT3(0.0f, 1.0f,  0.0f), DirectX::XMFLOAT2(1.0f, 1.0f) },

        // --- Bottom Face (Normal pointing -Y) ---
        { DirectX::XMFLOAT3(-1.0f, -1.0f,  1.0f), DirectX::XMFLOAT3(0.0f, -1.0f, 0.0f), DirectX::XMFLOAT2(0.0f, 1.0f) },
        { DirectX::XMFLOAT3(-1.0f, -1.0f, -1.0f), DirectX::XMFLOAT3(0.0f, -1.0f, 0.0f), DirectX::XMFLOAT2(0.0f, 0.0f) },
        { DirectX::XMFLOAT3(1.0f, -1.0f, -1.0f), DirectX::XMFLOAT3(0.0f, -1.0f, 0.0f), DirectX::XMFLOAT2(1.0f, 0.0f) },
        { DirectX::XMFLOAT3(1.0f, -1.0f,  1.0f), DirectX::XMFLOAT3(0.0f, -1.0f, 0.0f), DirectX::XMFLOAT2(1.0f, 1.0f) },

        // --- Left Face (Normal pointing -X) ---
        { DirectX::XMFLOAT3(-1.0f, -1.0f,  1.0f), DirectX::XMFLOAT3(-1.0f, 0.0f, 0.0f), DirectX::XMFLOAT2(0.0f, 1.0f) },
        { DirectX::XMFLOAT3(-1.0f,  1.0f,  1.0f), DirectX::XMFLOAT3(-1.0f, 0.0f, 0.0f), DirectX::XMFLOAT2(0.0f, 0.0f) },
        { DirectX::XMFLOAT3(-1.0f,  1.0f, -1.0f), DirectX::XMFLOAT3(-1.0f, 0.0f, 0.0f), DirectX::XMFLOAT2(1.0f, 0.0f) },
        { DirectX::XMFLOAT3(-1.0f, -1.0f, -1.0f), DirectX::XMFLOAT3(-1.0f, 0.0f, 0.0f), DirectX::XMFLOAT2(1.0f, 1.0f) },

        // --- Right Face (Normal pointing +X) ---
        { DirectX::XMFLOAT3(1.0f, -1.0f, -1.0f), DirectX::XMFLOAT3(1.0f, 0.0f, 0.0f), DirectX::XMFLOAT2(0.0f, 1.0f) },
        { DirectX::XMFLOAT3(1.0f,  1.0f, -1.0f), DirectX::XMFLOAT3(1.0f, 0.0f, 0.0f), DirectX::XMFLOAT2(0.0f, 0.0f) },
        { DirectX::XMFLOAT3(1.0f,  1.0f,  1.0f), DirectX::XMFLOAT3(1.0f, 0.0f, 0.0f), DirectX::XMFLOAT2(1.0f, 0.0f) },
        { DirectX::XMFLOAT3(1.0f, -1.0f,  1.0f), DirectX::XMFLOAT3(1.0f, 0.0f, 0.0f), DirectX::XMFLOAT2(1.0f, 1.0f) }
    };

    ///////////////////////////////////////////////////////////////////////////////////////////////

    WORD IndexData[] =
    {
        0,  1,  2,    0,  2,  3,  // Front
        4,  5,  6,    4,  6,  7,  // Back
        8,  9,  10,   8,  10, 11, // Top
        12, 13, 14,   12, 14, 15, // Bottom
        16, 17, 18,   16, 18, 19, // Left
        20, 21, 22,   20, 22, 23  // Right
    };
    // Cube 1
    Cube1 = new Object::Mesh(_device, VertexData, IndexData, ArraySize(VertexData), ArraySize(IndexData));
    Cube1->SetInputLayout(_inputLayoutSimple);
    Cube1->SetVertexShader(_vertexShaderSimple);
    Cube1->SetFragmentShader(_pixelShaderSimple);

    // Cube 2
    Cube2 = new Object::Mesh(_device, VertexData, IndexData, ArraySize(VertexData), ArraySize(IndexData));
    Cube2->SetInputLayout(_inputLayoutCustom);
    Cube2->SetVertexShader(_vertexShaderCustom);
    Cube2->SetFragmentShader(_pixelShaderCustom);
    
    Cube2->Parent = Cube1;
    ObjectHandler->AddObject(Cube1);
    ObjectHandler->AddObject(Cube2);

}

//ImGui is a simple UI framework for development, it is not designed for release quality UI
void DX11Framework::InitImGui()
{
    //This project only contains ImGui implementations for Win32 and DirectX
    //ImGui works across many backends, for full specs see https://github.com/ocornut/imgui/
    ImGui_ImplWin32_EnableDpiAwareness();
    float main_scale = ImGui_ImplWin32_GetDpiScaleForMonitor(::MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY));

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    //ImGuiIO& io = ImGui::GetIO();
    //io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls

    // Setup scaling
    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(main_scale);
    style.FontScaleDpi = main_scale;

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();

    // Setup Platform/Renderer backends
    ImGui_ImplWin32_Init(_windowHandle);
    ImGui_ImplDX11_Init(_device.Get(), _immediateContext.Get());
}

void DX11Framework::InitPipelineVariables()
{
    //Input Assembler
    _immediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);   
    _immediateContext->IASetInputLayout(_inputLayoutSimple.Get());

    //Rasterizer
    D3D11_RASTERIZER_DESC rasterizerDesc = {};
    rasterizerDesc.FillMode = D3D11_FILL_SOLID;
    rasterizerDesc.CullMode = D3D11_CULL_BACK;

    ThrowOnFail(_device->CreateRasterizerState(&rasterizerDesc, _rasterizerState.GetAddressOf()));

    D3D11_RASTERIZER_DESC wireframeDesc = {};
    wireframeDesc.FillMode = D3D11_FILL_WIREFRAME;
    wireframeDesc.CullMode = D3D11_CULL_NONE;

    ThrowOnFail(_device->CreateRasterizerState(&wireframeDesc, _wireframeState.GetAddressOf()));

    _immediateContext->RSSetState(_rasterizerState.Get());

    //Viewport Values
    _viewport = { 0.0f, 0.0f, (float)_WindowWidth, (float)_WindowHeight, 0.0f, 1.0f };
    _immediateContext->RSSetViewports(1, &_viewport);

    //Constant Buffer
    ObjectHandler->InitConstantBuffer(_immediateContext, _device);


    // anisotropicSampling

    D3D11_SAMPLER_DESC samplerDesc = {};
    samplerDesc.Filter = D3D11_FILTER_ANISOTROPIC;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.MipLODBias = 0;
    samplerDesc.MaxAnisotropy = D3D11_REQ_MAXANISOTROPY;
    samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    samplerDesc.MinLOD = 0;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

    ThrowOnFail(_device->CreateSamplerState(&samplerDesc, _anisotropicSampler.GetAddressOf()));
    _immediateContext->PSSetSamplers(0, 1, _anisotropicSampler.GetAddressOf());

    const uint32_t pixel =
        (255 << 24) | //Red
        (0 << 16) | //Green
        (0 << 8) | //Blue
        (255); //Alpha


    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = 1;
    desc.Height = 1;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_IMMUTABLE;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = &pixel;
    initData.SysMemPitch = sizeof(pixel);

    Microsoft::WRL::ComPtr<ID3D11Texture2D> texture = nullptr;
    HRESULT hr = _device->CreateTexture2D(&desc, &initData, &texture);
    _device->CreateShaderResourceView(texture.Get(), nullptr, _defaultTex.GetAddressOf());
    _immediateContext->PSSetShaderResources(0, 1, _defaultTex.GetAddressOf());
}

void DX11Framework::InitRunTimeData()
{    
    //Camera
    DirectX::XMFLOAT3 Eye = DirectX::XMFLOAT3(0, 0, -3.0f);
    DirectX::XMFLOAT3 At = DirectX::XMFLOAT3(0, 0, 0);
    DirectX::XMFLOAT3 Up = DirectX::XMFLOAT3(0, 1, 0);

    DirectX::XMStoreFloat4x4(&Camera.View, DirectX::XMMatrixLookAtLH(DirectX::XMLoadFloat3(&Eye), DirectX::XMLoadFloat3(&At), DirectX::XMLoadFloat3(&Up)));

    //Projection
    float aspect = _viewport.Width / _viewport.Height;
    DirectX::XMMATRIX perspective = DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(90), aspect, 0.01f, 100.0f);
    DirectX::XMStoreFloat4x4(&Camera.Projection, perspective);

    DirectX::CreateDDSTextureFromFile(_device.Get(), _immediateContext.Get(), L"Assets/Textures/Create_COLOR.dds", nullptr, _createTex.GetAddressOf());
}

DX11Framework::~DX11Framework()
{
    delete Cube1;
    delete Cube2;

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}

void DX11Framework::Update()
{
    //Static initializes this value only once    
    static ULONGLONG frameStart = GetTickCount64();

    ULONGLONG frameNow = GetTickCount64();
    deltaTime = (frameNow - frameStart) / 1000.0f;
    frameStart = frameNow;

   
    Cube1->SetWorldLocation(Location{ 0.0f, 0.0f, 10.0f });
    Cube2->SetLocalLocation(Location{ 0.0f, 0.0f, -5.0f });

    Cube1->SetRotation(Rotation{ 0.0f, simpleCount , 0.0f });
    Cube2->SetRotation(Rotation{ simpleCount,  0.0f, 0.0f });


    if (IsKeyActive(SCANCODE_A))
    {
        _immediateContext->RSSetState(_wireframeState.Get());
    }
    else
    {
        _immediateContext->RSSetState(_rasterizerState.Get());
    }

    simpleCount += deltaTime;

}

void DX11Framework::Draw()
{                
    SetUpUI();
    //Present unbinds render target, so rebind and clear at start of each frame
    float backgroundColor[4] = { 0.125f, 0.125f, 0.125f, 1.0f };  
    _immediateContext->OMSetRenderTargets(1, _frameBufferView.GetAddressOf(), _depthStencilView.Get());
    _immediateContext->ClearRenderTargetView(_frameBufferView.Get(), backgroundColor);
    _immediateContext->ClearDepthStencilView(_depthStencilView.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);
   


    //Set object variables and draw
    ObjectHandler->DrawAll(_immediateContext, Camera);

    //UI renders last, as this is painted over whatver is on screen
    RenderUI();

    //Present Backbuffer to screen
    _swapChain->Present(0, 0);
}

void DX11Framework::SetUpUI() const
{
    //Can be done at any point in a frame
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    //ImGui::ShowDemoWindow();

    ImGui::Begin("Simple Metrics");
    ImGui::Text("Time since start: %.3f", simpleCount);
    float angle = DirectX::XMConvertToDegrees(simpleCount);
    ImGui::Text("Square Z rotation: %.0f°", std::fmod(angle, 360.f));
    ImGui::End();
}

void DX11Framework::RenderUI()
{
    // Must be done after drawing objects and before present
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}