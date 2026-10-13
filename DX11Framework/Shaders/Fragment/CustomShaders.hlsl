struct InVals
{
    float4 position : SV_POSITION;
    float3 PosW : WORLD_POSITION;
    
    
    // Lighting
    float3 normal : NORMAL;
    float3 direction : DIRECTION;
    float4 ambiant : AMBIENT;
    float4 diffuse : DIFFUSE;
    
};

float4 main(InVals input) : SV_TARGET
{   
    float3 lightDirection = normalize(input.direction - input.PosW);
    float1 diffuse = saturate(dot(lightDirection, input.normal));
    
    return diffuse;
}