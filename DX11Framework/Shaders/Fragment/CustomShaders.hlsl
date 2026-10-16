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
};


Texture2D diffuseTex : register(t0);
SamplerState anistropicSampler : register(s0);

struct InVals
{
    float4 position : SV_POSITION;  
    float3 worldNormal : WORLD_NORMAL;
    float U : TEXCOORD_U; // Padding using UVs
    float3 viewDir : CAMERA_POSITION;
    float V : TEXCOORD_V; // Padding using UVs
    

    Material material : MATERIAL;
    Light light : LIGHT;
};

// Pixel
float4 main(InVals input) : SV_TARGET
{
    float2 TextCoord = float2(input.U, input.V);
    float4 textColor = diffuseTex.Sample(anistropicSampler, TextCoord);

    // Diffuse
    float diffuseAmount = saturate(dot(input.worldNormal, input.light.direction));
    float4 diffuse = diffuseAmount * (input.light.diffuse * textColor);
    
    // Specular
    float3 reflectDir = reflect(-input.light.direction, input.worldNormal);
    
    float RdotV = saturate(dot(reflectDir, input.viewDir));
    float specularPower = pow(RdotV, 32.0f);
    float4 specularOut = input.light.diffuse * (specularPower * input.material.specular) * textColor;
    
    float4 color = diffuse + specularOut;
    
    return color;
}