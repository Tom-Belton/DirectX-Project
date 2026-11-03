cbuffer ConstantBuffer : register(b0)
{
    float4x4 Projection;
    float4x4 View;
    float4x4 World;
}
struct Out
{
    float4 Position : SV_POSITION;
    float2 TextCoords : UV;
};
Out main(float3 Position : POSITION, float2 TextCoords : TEXTCOORD)
{
    Out output;
    
    float4 Pos4 = float4(Position, 1.0f);
    output.Position = mul(Pos4, World);
    output.Position = mul(output.Position, View);
    output.Position = mul(output.Position, Projection);
    output.Position = output.Position.xyww;
    
    output.TextCoords = TextCoords;
   
    
    return output;
}