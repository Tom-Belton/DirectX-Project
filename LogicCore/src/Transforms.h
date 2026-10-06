#pragma once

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

struct Location : public Vector3D
{
public:
	Location operator+=(Vector other);
	Location operator-=(Vector other);
	Location operator*=(Vector other);
	Location operator/=(Vector other);

	Location operator+(Vector other);
	Location operator-(Vector other);
	Location operator*(Vector other);
	Location operator/(Vector other);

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

struct Rotation : public Vector3D
{

};