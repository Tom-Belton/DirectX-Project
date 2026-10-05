#pragma once

#include <DirectXMath.h>


typedef struct Vector
{
	float X = 0.0f;
	float Y = 0.0f;
	float Z = 0.0f;

}Vector3D;

struct Location : public Vector3D
{

};

struct Rotation : public Vector3D
{

};

struct Scale : public Vector3D
{

};