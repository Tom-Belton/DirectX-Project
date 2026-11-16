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

Texture2D diffuseTex : register(t0);
Texture2D specularTex : register(t1);
Texture2D normalTex : register(t2);

SamplerState anistropicSampler : register(s0);

struct InVals
{
    float4 position : SV_POSITION;
    float3 posW : WORLD_POSITION;
    float u : U;
    float v : V;
    float3 cameraLoc : CAMERA_POSITION;
    
    TBN_Data tbn : TBN;
    Light light : LIGHT;
    
};




// Pixel
float4 main(InVals input) : SV_TARGET
{
    float2 UV = float2(input.u, input.v);
    float3 CameraDir = normalize(input.cameraLoc - input.posW);
    
    float4 textColor = diffuseTex.Sample(anistropicSampler, UV);
    float3 NormalMap = normalTex.Sample(anistropicSampler, UV).rgb;
    float specular = specularTex.Sample(anistropicSampler, UV).r;
    
    
    NormalMap = (NormalMap * 2.0f) - 1.0f;
    float3 bumpNormal = (NormalMap.r * input.tbn.tangentW) + (NormalMap.g * input.tbn.binormalW) + (NormalMap.b * input.tbn.normalW);
    bumpNormal = normalize(bumpNormal);
    
    // Diffuse
    float NdotL = saturate(dot(bumpNormal, input.light.direction));
    float4 diffuse = NdotL * textColor * input.light.diffuse;
    
    // Specular 
    float3 reflection = reflect(-input.light.direction, bumpNormal);
    float RdotV = max(dot(reflection, CameraDir), 0.0f);
    float specularIntensity = pow(RdotV, 256.0f);
    
    float4 specularOut = input.light.diffuse * specularIntensity * specular;
    
    
    float4 color = diffuse + specularOut;
    
    return color;
    // return float4(input.tbn.tangentW, 1);

}

//    float3x3 TBN_Matrix = float3x3(normalize(input.tbn.tangentW), normalize(input.tbn.binormalW), normalize(input.tbn.normalW));
