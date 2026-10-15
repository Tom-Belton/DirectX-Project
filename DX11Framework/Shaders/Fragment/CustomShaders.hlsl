struct InVals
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

// Pixel
float4 main(InVals input) : SV_TARGET
{   
    float3 normal = normalize(input.worldNormal);
    float3 viewDir = normalize(input.cameraPos - input.PosW);
    
   
    // Diffuse
    float diffuseAmount = saturate(dot(normal, input.lightDirection));
    float4 diffuse = diffuseAmount * (input.objDiffuse * input.lightDiffuse);
    
    // Specular
    float3 reflectDir = reflect(-input.lightDirection, normal);
    
    float RdotV = saturate(dot(reflectDir, viewDir));
    float specularPower = pow(RdotV, 32.0f);
    float4 specularOut = input.lightDiffuse * (specularPower * input.specular) * input.objDiffuse;
    
    float4 color = input.ambient + diffuse + specularOut;
    
    return color;
}