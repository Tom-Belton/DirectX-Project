#include "Lighting.h"

ID3D11ShaderResourceView** Material::GetMaterials()
{

    ID3D11ShaderResourceView* textures[]
    {
        DiffuseTexture.Get(),
        SpecularTexture.Get(),
        NormalTexture.Get()
    };
    return textures;
}
