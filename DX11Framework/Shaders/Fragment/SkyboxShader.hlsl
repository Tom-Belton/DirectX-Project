
TextureCube skybox : register(t0);

SamplerState anistropicSampler : register(s0);

struct InVals
{
    float4 Position : SV_POSITION;
    float3 TexCoords : TEXCOORD;
};
float4 main(InVals input) : SV_TARGET
{
    float4 textColor = skybox.Sample(anistropicSampler, input.TexCoords);
    
    return textColor;
}