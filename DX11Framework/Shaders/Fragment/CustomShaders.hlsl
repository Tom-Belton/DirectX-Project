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


Texture2D diffuseTex : register(t0);
Texture2D specularTex : register(t1);
Texture2D normalTex : register(t2);

SamplerState anistropicSampler : register(s0);

struct InVals
{
    float4 position : SV_POSITION;  
    float3 worldNormal : WORLD_NORMAL;
    float3 viewDir : CAMERA_POSITION;
    
    float2 UV : UV_MAPPING;
    

    // Material material : MATERIAL;
    Light light : LIGHT;
};

// Pixel
float4 main(InVals input) : SV_TARGET
{
    float4 textColor = diffuseTex.Sample(anistropicSampler, input.UV);
    float4 NormalMap = normalTex.Sample(anistropicSampler, input.UV);
    float specular = specularTex.Sample(anistropicSampler, input.UV);
    
    // Normals
    /* NormalMap = (NormalMap * 2.0f) - 1.0f;
    float3 bumpNormal = (NormalMap.x * input.worldNormal) + (NormalMap.y * input.worldNormal) + (NormalMap.z * input.worldNormal);
    bumpNormal = normalize(bumpNormal); */
    
    // Diffuse
    float diffuseAmount = saturate(dot(input.worldNormal, input.light.direction));
    float4 diffuse = diffuseAmount * (input.light.diffuse * textColor);
    
    // Specular
    float3 reflectDir = reflect(input.light.direction, input.worldNormal);
    
    float RdotV = saturate(dot(reflectDir, input.viewDir));
    float specularPower = pow(RdotV, 32.0f);
    float4 specularOut = input.light.diffuse * (specularPower * specular) * textColor;
    
    
    float4 color = diffuse + specularOut;
    
    return color;
}