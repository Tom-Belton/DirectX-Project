Texture2D diffuseTex : register(t0);
SamplerState anistropicSampler : register(s0);

struct Light
{
    float4 diffuse;
    float3 direction;
    float pad;
};
struct TBN_Data
{
    float3 normalW;
    float3 tangentW;
    float3 binormalW;
    
};

cbuffer ConstantBuffer : register(b0)
{
    float4x4 Projection;
    float4x4 View;
    float4x4 World;
    
    Light light;
    
}
struct Out
{
    float4 position : SV_POSITION;
    float3 posW : WORLD_POSITION;
    float u : U;
    float v : V;
    float3 cameraLoc : CAMERA_POSITION;
    
    TBN_Data tbn : TBN;
    Light light : LIGHT;
    
};




// Vertex
Out main(float3 Position : POSITION, float2 TexCoord : TEXCOORD, float3 Normal : NORMAL, float4 Tangent : TANGENT)
{
    Out output = (Out) 0;
    
    float4 Pos4 = float4(Position, 1.0f);
    output.position = mul(Pos4, World);
    output.posW = output.position;
    
    // Updates TBN data
    
    // output.tbn.normal = float4(normalize(mul(Normal, (float3x3) World)), 0);
    output.tbn.normalW = normalize(mul(Normal, (float3x3) World));
    output.tbn.tangentW = normalize(mul(Tangent.xyz, (float3x3) World));
    output.tbn.binormalW = normalize(cross(output.tbn.normalW.xyz, output.tbn.tangentW.xyz));
    
    // Give camera loc
    float3 r1 = float3(View._11, View._21, View._31);
    float3 r2 = float3(View._12, View._22, View._32);
    float3 r3 = float3(View._13, View._23, View._33);
    float3 t = float3(View._41, View._42, View._43);
    output.cameraLoc = float3(-dot(t, r1), -dot(t, r2), -dot(t, r3));

    output.position = mul(output.position, View);
    output.position = mul(output.position, Projection);
  
    
    output.light.direction = normalize(light.direction - output.posW);
    
    
    
    output.u = TexCoord.x;
    output.v = TexCoord.y;
    output.light.diffuse = light.diffuse;
    
    
    return output;
}

