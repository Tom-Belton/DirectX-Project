cbuffer ConstantBuffer : register(b0)
{
    float4x4 Projection;
    float4x4 View;
    float4x4 World;
    
    float4 ambiant;
    float4 diffuse;
    float3 direction;
}
struct Out
{
    float4 position : SV_POSITION;
    float3 PosW : WORLD_POSITION;
    
    
    // Lighting
    float3 normal : NORMAL;
    float3 direction : DIRECTION;
    float4 ambiant : AMBIENT;
    float4 diffuse : DIFFUSE;
    
};

Out main(float3 Position : POSITION, float3 Normal : NORMAL)
{
    Out output = (Out) 0;
    
    float4 Pos4 = float4(Position, 1.0f);
    output.position = mul(Pos4, World);
    output.PosW = output.position.xyz;
    
    output.normal = normalize(mul(Normal, (float3x3) World));
    
    
    output.position = mul(output.position, View);
    output.position = mul(output.position, Projection);
    
    output.normal = mul(Normal, World);
    output.normal = mul(Normal, View);
    output.normal = mul(Normal, Projection);
    output.normal = normalize(Normal);
    
    output.direction = direction;
    output.ambiant = ambiant;
    output.diffuse = diffuse;
    
    return output;
}

// D3D11 ERROR: ID3D11DeviceContext::DrawIndexed: Input Assembler - Vertex Shader linkage error: Signatures between stages are incompatible. The input stage requires Semantic/Index (NORMAL,0) as input, but it is not provided by the output stage. [ EXECUTION ERROR #342: DEVICE_SHADER_LINKAGE_SEMANTICNAME_NOT_FOUND]
