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
    float3 posW : WORLD_POSITION;
    float3 viewDir : CAMERA_POSITION;
    float3 normal : NORMAL;
    float2 UV : TEXCOORD;
       
    // Material material : MATERIAL;
    Light light : LIGHT;
    
};




// Pixel
float4 main(InVals input) : SV_TARGET
{
    float4 textColor = diffuseTex.Sample(anistropicSampler, input.UV);
    float3 NormalMap = normalTex.Sample(anistropicSampler, input.UV).rgb;
    float specular = specularTex.Sample(anistropicSampler, input.UV);
    
    
    
    // Diffuse
    // Change input.Normal to bumpNormal?
    float diffuseAmount = saturate(dot(input.normal, input.light.direction));
    float4 diffuse = saturate(diffuseAmount * textColor);
    
    // Specular
    float3 reflectDir = reflect(input.light.direction, input.normal);
    
    float RdotV = saturate(dot(reflectDir, input.viewDir));
    float specularPower = pow(RdotV, 32.0f);
    float4 specularOut = input.light.diffuse * (specularPower * specular) * textColor;
    
    
    float4 color = diffuse + specularOut;
    
    return color;

}
/*
    float3 binormal = normalize(cross(input.normal, tangent));


 NormalMap = (NormalMap * 2.0f) - 1.0f;
 float3 bumpNormal = (NormalMap.x * tangent) + (NormalMap.y * binormal) + (NormalMap.z * input.normal);
 bumpNormal = normalize(bumpNormal);

float3x3 TBN = CalculateTangent(input.posW, normalize(input.normal), input.UV);
    
    
    // Normals
    NormalMap = (NormalMap * 2.0f) - 1.0f;
    float3 bumpNormal = mul(NormalMap, TBN);
    bumpNormal = normalize(bumpNormal);
    
*/