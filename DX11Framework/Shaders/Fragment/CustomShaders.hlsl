struct InVals
{
    float4 position : SV_POSITION;
    float3 worldNormal : WORLD_NORMAL;
    
    // Lighting
    float3 lightDirection : DIRECTION;
    float4 ambient : AMBIENT;
    float4 objDiffuse : OBJ_DIFFUSE;
    float4 lightDiffuse : LIGHT_DIFFUSE;
    
};

// Pixel
float4 main(InVals input) : SV_TARGET
{   
    float3 normal = normalize(input.worldNormal);
    
    float diffuseAmount = saturate(dot(input.lightDirection, normal));
    float4 diffuse = diffuseAmount * (input.objDiffuse * input.lightDiffuse);
    float4 color = input.ambient + diffuse;
    
    return color;
}