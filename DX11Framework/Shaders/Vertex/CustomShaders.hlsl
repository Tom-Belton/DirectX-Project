cbuffer ConstantBuffer : register(b0)
{
    float4x4 Projection;
    float4x4 View;
    float4x4 World;
    
    float4 ambient;
    float4 objDiffuse;
    float4 lightDiffuse;
    float1 specular;
    float3 direction;
    
}
struct Out
{
    float4 position : SV_POSITION;
    float3 PosW : WORLD_POSITION;
    float3 worldNormal : WORLD_NORMAL;
    float3 cameraPos : CAMERA_POSITION;

    // Lighting
    float4 ambient : AMBIENT;
    float4 objDiffuse : OBJ_DIFFUSE;
    float4 lightDiffuse : LIGHT_DIFFUSE;
    float1 specular : SPECULAR;
    float3 lightDirection : DIRECTION;
    
};

// Vertex
Out main(float3 Position : POSITION, float3 Normal : NORMAL)
{
    Out output = (Out) 0;
    
    float4 Pos4 = float4(Position, 1.0f);
    output.position = mul(Pos4, World);
    
    output.PosW = output.position.xyz;
    output.worldNormal = normalize(mul(Normal, (float3x3) World));
    // normalize(mul(Normal, (float3x3) World));
    output.lightDirection = normalize(direction - output.PosW);
    
    output.cameraPos = float3(0, 0, 0);
    
    output.position = mul(output.position, View);
    output.position = mul(output.position, Projection);
    
    
    output.ambient = ambient;
    output.objDiffuse = objDiffuse;
    output.lightDiffuse = lightDiffuse;
    output.specular = specular;
    
    return output;
}

