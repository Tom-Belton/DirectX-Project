struct InVals
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
    float3 PosW : WORLD_POSITION;
    
};

float4 main(InVals input) : SV_TARGET
{
    float x = floor(input.PosW.x * 5);
    float y = floor(input.PosW.y * 5);
    
    float checker = abs(fmod(x + y, 2));
    
    return input.color;
}