#pragma once

#include "Mesh.h"
#include <d3d11_4.h>
#include <wrl.h>

namespace TerrainGen
{
	MeshData CreateGrid(Microsoft::WRL::ComPtr<ID3D11Device> device, float width, float height, float colums, float rows);
}