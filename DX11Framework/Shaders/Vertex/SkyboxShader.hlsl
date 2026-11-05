cbuffer ConstantBuffer : register(b0)
{
    float4x4 Projection;
    float4x4 View;
    float4x4 World;
}
struct Out
{
    float4 Position : SV_POSITION;
    float3 TexCoords : TEXCOORD;
};
Out main(float3 Position : POSITION, float3 TexCoords : TEXCOORD)
{
    Out output;
    
    float4 Pos4 = float4(Position, 1.0f);
    
    // Camera Location to add
    float3 r1 = float3(View._11, View._21, View._31);
    float3 r2 = float3(View._12, View._22, View._32);
    float3 r3 = float3(View._13, View._23, View._33);
    float3 t = float3(View._41, View._42, View._43);
    float3 cameraLoc = float3(-dot(t, r1), -dot(t, r2), -dot(t, r3));

    
    output.Position = mul(Position, View);
    output.Position = mul(output.Position, Projection);
    output.Position = output.Position.xyww;
    
    output.TexCoords = TexCoords;
   
    
    return output;
}