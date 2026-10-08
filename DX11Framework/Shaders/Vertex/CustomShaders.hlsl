cbuffer ConstantBuffer : register(b0)
{
    float4x4 Projection;
    float4x4 View;
    float4x4 World;
    float4x4 Local;
    float4x4 Rotation;
}

struct Out
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
    float3 PosW : WORLD_POSITION;
    
};

Out main(float3 Position : POSITION, float4 Color : COLOR)
{
    Out output = (Out) 0;

    float4 Pos4 = float4(Position, 1.0f);
    float4x4 mat = mul(Rotation, Local);
    mat = mul(mat, World);
    output.position = mul(Pos4, mat);
    
    // If we want the motion to be on the gpu
    // output.position.y += sin(timeSinceStart);
    
    // DirectX::XMMATRIX localTransform = DirectX::XMMatrixRotationRollPitchYaw(GetXYZ(MeshRotation)) * DirectX::XMMatrixTranslation(GetXYZ(LocalLocation));
    // DirectX::XMMATRIX worldTransform = localTransform * DirectX::XMMatrixTranslation(GetXYZ(WorldLocation));
    
    
    output.PosW = output.position;
    
    output.position = mul(output.position, View);
    output.position = mul(output.position, Projection);
    
    output.color = Color;
    
    return output;
}