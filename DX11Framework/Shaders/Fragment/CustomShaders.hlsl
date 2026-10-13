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
    float3 N = normalize(input.normal);
    float3 L = normalize(input.direction);
    
    float val = saturate(dot(N, L));
    float3 diffuseLighting = input.ambiant.rgb + (input.diffuse.rgb * val);;
    
    return float4(diffuseLighting, 1.0f);
}