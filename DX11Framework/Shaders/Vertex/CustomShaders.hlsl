struct Material
{
    float4 ambient;
    float4 diffuse;
    float specular;
    float3 pad;
};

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
    
    Material object;
    Light light;
    
}
Texture2D diffuseTex : register(t0);
SamplerState anistropicSampler : register(s0);
struct Out
{
    float4 position : SV_POSITION;
    float3 worldNormal : WORLD_NORMAL;
    float U : TEXCOORD_U; // Padding using UVs
    float3 viewDir : CAMERA_POSITION;
    float V : TEXCOORD_V; // Padding using UVs

    Material material : MATERIAL;
    Light light : LIGHT;
    
    
};

// Vertex
Out main(float3 Position : POSITION, float3 Normal : NORMAL, float2 TextCoord : TEXCOORD)
{
    Out output = (Out) 0;
    
    float4 Pos4 = float4(Position, 1.0f);
    output.position = mul(Pos4, World);
    
    output.worldNormal = normalize(mul(Normal, (float3x3) World));
    // normalize(mul(Normal, (float3x3) World));
    output.light.direction = normalize(light.direction - output.position.xyz);
    
    // Apply camera loc
    // output.position = mul(output.position, float4(1, 1, 1, 1));
    
    // Give camera loc
    output.viewDir = normalize(float3(0, 0, 0) - output.position.xyz);
    
    
    output.position = mul(output.position, View);
    output.position = mul(output.position, Projection);
    
    output.U = TextCoord.x;
    output.V = TextCoord.y;
    output.material.ambient = object.ambient;
    output.material.diffuse = object.diffuse;
    output.material.specular = object.specular;
    output.light.diffuse = light.diffuse;
    
    return output;
}

