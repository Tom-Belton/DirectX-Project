#pragma once

#define Get_XYZ(R) R.X, R.Y, R.Z
#define Get_xyz(R) R.x, R.y, R.z




typedef struct Vector
{
public:
	float X = 0.0f;
	float Y = 0.0f;
	float Z = 0.0f;

	Vector operator+=(Vector other);
	Vector operator-=(Vector other);
	Vector operator*=(Vector other);
	Vector operator/=(Vector other);

	Vector operator+(Vector other);
	Vector operator-(Vector other);
	Vector operator*(Vector other);
	Vector operator/(Vector other);

	Vector operator*=(float other);
	Vector operator/=(float other);
	Vector operator*(float other);
	Vector operator/(float other);

}Vector3D;

struct Location
{
public:
	float X = 0.0f;
	float Y = 0.0f;
	float Z = 0.0f;


	Location operator+=(Location other);
	Location operator-=(Location other);
	Location operator*=(Location other);
	Location operator/=(Location other);

	Location operator+(Location other);
	Location operator-(Location other);
	Location operator*(Location other);
	Location operator/(Location other);

	Location operator*=(float other);
	Location operator/=(float other);
	Location operator*(float other);
	Location operator/(float other);
};

struct Rotation
{
public:
	float X = 0.0f;
	float Y = 0.0f;
	float Z = 0.0f;

	Rotation operator+(Vector other);
	Rotation operator-(Vector other);
	Rotation operator*(Vector other);
	Rotation operator/(Vector other);

	Rotation operator+=(Rotation other);
	Rotation operator-=(Rotation other);
	Rotation operator*=(Rotation other);
	Rotation operator/=(Rotation other);

	Rotation operator+(Rotation other);
	Rotation operator-(Rotation other);
	Rotation operator*(Rotation other);
	Rotation operator/(Rotation other);

	Rotation operator*=(float other);
	Rotation operator/=(float other);
	Rotation operator*(float other);
	Rotation operator/(float other);
};

