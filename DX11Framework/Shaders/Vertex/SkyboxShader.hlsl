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

    float4x4 viewNoTranslation = float4x4(
        float4(View[0].xyz, 0.0f),
        float4(View[1].xyz, 0.0f),
        float4(View[2].xyz, 0.0f),
        float4(0.0f, 0.0f, 0.0f, 1.0f)
    );
    float4 Pos4 = float4(Position, 1.0f);
    output.Position = mul(Pos4, viewNoTranslation);
    output.Position = mul(output.Position, Projection);
    output.Position = output.Position.xyww;
    
    output.TexCoords = output.Position;
   
    
    return output;
}