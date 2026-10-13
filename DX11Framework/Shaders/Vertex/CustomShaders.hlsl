cbuffer ConstantBuffer : register(b0)
{
    float4x4 Projection;
    float4x4 View;
    float4x4 CameraWorld;
    float4x4 ObjectWorld;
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
    output.position = mul(Pos4, ObjectWorld);

    
    output.PosW = output.position;
    
    output.position = mul(output.position, CameraWorld);
    output.position = mul(output.position, View);
    output.position = mul(output.position, Projection);
    
    output.color = Color;
    
    return output;
}