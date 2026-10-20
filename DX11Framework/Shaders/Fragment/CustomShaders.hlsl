struct VertexData
{
    float3 normal;
    float1 pad;
    
    float3 tangent;
    float1 pad1;
    
    float3 binormal;
    float1 pad2;
    
    float2 UV;
    float2 pad3;
    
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
    float3 posW : WORLD_POSITION;
    float3 viewDir : CAMERA_POSITION;
    float3 normal : NORMAL;
    float2 UV : TEXCOORD;
       
    // Material material : MATERIAL;
    Light light : LIGHT;
    
};


float3x3 CalculateTangent(float3 normal, float3 posW, float2 UVs)
{
    
    float3 dXpos = ddx(posW);
    float3 dYpos = ddy(posW);
    float2 dXuv = ddx(UVs);
    float2 dYuv = ddy(UVs);

    float3 r1 = cross(dYpos, normal);
    float3 r2 = cross(normal, dXpos);
    
    float3 tangent = r1 * dXuv.x + r2 * dYuv.x;
    float3 bitangent = r1 * dXuv.y + r2 * dYuv.y;

    tangent = normalize(tangent - normal * dot(normal, tangent));
    bitangent = normalize(bitangent - normal * dot(normal, bitangent) - tangent * dot(tangent, bitangent));

    // Return the matrix construct
    return float3x3(tangent, bitangent, normal);
    
    /*
    float3 p_dx = ddx(posW);
    float3 p_dy = ddy(posW);
    float2 tc_dx = ddx(UVs);
    float2 tc_dy = ddy(UVs);

    float3 dyCross = cross(p_dy, normal);
    float3 dxCross = cross(normal, p_dx);

    float3 T = (p_dx * tc_dy.y - p_dy * tc_dx.y) / (tc_dx.x * tc_dy.y - tc_dx.y * tc_dy.x);
    
    // Gram-Schmidt correction to keep it perfectly orthogonal to the vertex normal
    T = normalize(T - dot(T, normal) * normal);

    return T;
    */
}

// Pixel
float4 main(InVals input) : SV_TARGET
{
    float4 textColor = diffuseTex.Sample(anistropicSampler, input.UV);
    float3 NormalMap = normalTex.Sample(anistropicSampler, input.UV).rgb;
    float specular = specularTex.Sample(anistropicSampler, input.UV);
    
    float3x3 TBN = CalculateTangent(input.posW, normalize(input.normal), input.UV);
    
    
    float3 tangentNormal;
    tangentNormal.xy = NormalMap.xy * 2.0 - 1.0;
    tangentNormal.z = sqrt(max(0.0, 1.0 - dot(tangentNormal.xy, tangentNormal.xy)));
    
    // Normals
    NormalMap = (NormalMap * 2.0f) - 1.0f;
    float3 bumpNormal = mul(tangentNormal, TBN);
    bumpNormal = normalize(bumpNormal);
    
    // Diffuse
    // Change input.Normal to bumpNormal?
    float diffuseAmount = saturate(dot(input.normal, input.light.direction));
    float4 diffuse = diffuseAmount * (input.light.diffuse * textColor);
    
    // Specular
    float3 reflectDir = reflect(-input.light.direction, bumpNormal);
    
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
    
*/