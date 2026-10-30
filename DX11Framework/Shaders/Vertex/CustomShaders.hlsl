Texture2D diffuseTex : register(t0);
SamplerState anistropicSampler : register(s0);

struct Light
{
    float4 diffuse;
    float3 direction;
    float pad;
};


cbuffer ConstantBuffer : register(b0)
{
    float4x4 Projection;
    float4x4 View;
    float4x4 World;
    
    Light light;
    
}
struct IN
{
    float3 Position : POSITION;
    float2 TexCoord : TEXCOORD;
    float3 Normal : NORMAL;
    float3 Tangent : TANGENT;
    float3 Binormal : BINORMAL;
};
struct Out
{
    float4 position : SV_POSITION;
    float3 posW : WORLD_POSITION;
    float3 viewDir : CAMERA_POSITION;
    float3 normal : NORMAL;
    float2 UV : TEXCOORD;
       
    // Material material : MATERIAL;
    Light light : LIGHT;
    
};




// Vertex
Out main(IN input)
{
    Out output = (Out) 0;
    
    float4 Pos4 = float4(input.Position, 1.0f);
    output.position = mul(Pos4, World);
    output.posW = output.position;
   
    // Give camera loc
    output.viewDir = normalize(output.position.xyz - output.posW);

    output.position = mul(output.position, View);
    output.position = mul(output.position, Projection);
  
    
    output.light.direction = normalize(light.direction - output.posW);
    output.normal = normalize(mul(input.Normal, (float3x3) World));
    output.UV = input.TexCoord;
    output.light.diffuse = light.diffuse;
    
    
    return output;
}

