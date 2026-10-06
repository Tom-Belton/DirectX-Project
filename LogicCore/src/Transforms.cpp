#include "Transforms.h"

// Vectors
Vector Vector::operator+=(Vector other)
{
	return Vector{ other.X + X, other.Y + Y, other.Z + Z };
}
Vector Vector::operator-=(Vector other)
{
	return Vector{ other.X - X, other.Y - Y, other.Z - Z };
}
Vector Vector::operator*=(Vector other)
{
	return Vector{ other.X * X, other.Y * Y, other.Z * Z };
}
Vector Vector::operator/=(Vector other)
{
	return Vector{ other.X / X, other.Y / Y, other.Z / Z };
}


Vector Vector::operator+(Vector other)
{
	return Vector{ other.X + X, other.Y + Y, other.Z + Z };
}
Vector Vector::operator-(Vector other)
{
	return Vector{ other.X - X, other.Y - Y, other.Z - Z };
}
Vector Vector::operator*(Vector other)
{
	return Vector{ other.X * X, other.Y * Y, other.Z * Z };
}
Vector Vector::operator/(Vector other)
{
	return Vector{ X / other.X, Y / other.Y, Z / other.Z };
}


Vector Vector::operator*=(float other)
{
	return Vector{ other * X, other * Y, other * Z };
}
Vector Vector::operator/=(float other)
{
	return Vector{ X / other, Y / other, Z / other };
}
Vector Vector::operator*(float other)
{
	return Vector{ other * X, other * Y, other * Z };

}
Vector Vector::operator/(float other) 
{
	return Vector{ X / other, Y / other, Z / other };
}


// Location

// Vectors

Location Location::operator+=(Vector other)
{
	return Location{ other.X + X, other.Y + Y, other.Z + Z };
}
Location Location::operator-=(Vector other)
{
	return Location{ other.X - X, other.Y - Y, other.Z - Z };
}
Location Location::operator*=(Vector other)
{
	return Location{ other.X * X, other.Y * Y, other.Z * Z };
}
Location Location::operator/=(Vector other)
{
	return Location{ other.X / X, other.Y / Y, other.Z / Z };
}


Location Location::operator+(Vector other)
{
	return Location{ other.X + X, other.Y + Y, other.Z + Z };
}
Location Location::operator-(Vector other)
{
	return Location{ other.X - X, other.Y - Y, other.Z - Z };
}
Location Location::operator*(Vector other)
{
	return Location{ other.X * X, other.Y * Y, other.Z * Z };
}
Location Location::operator/(Vector other)
{
	return Location{ X / other.X, Y / other.Y, Z / other.Z };
}





Location Location::operator+=(Location other)
{
	return Location{ other.X + X, other.Y + Y, other.Z + Z };
}
Location Location::operator-=(Location other)
{
	return Location{ other.X - X, other.Y - Y, other.Z - Z };
}
Location Location::operator*=(Location other)
{
	return Location{ other.X * X, other.Y * Y, other.Z * Z };
}
Location Location::operator/=(Location other)
{
	return Location{ other.X / X, other.Y / Y, other.Z / Z };
}


Location Location::operator+(Location other)
{
	return Location{ other.X + X, other.Y + Y, other.Z + Z };
}
Location Location::operator-(Location other)
{
	return Location{ other.X - X, other.Y - Y, other.Z - Z };
}
Location Location::operator*(Location other)
{
	return Location{ other.X * X, other.Y * Y, other.Z * Z };
}
Location Location::operator/(Location other)
{
	return Location{ X / other.X, Y / other.Y, Z / other.Z };
}


Location Location::operator*=(float other)
{
	return Location{ other * X, other * Y, other * Z };
}
Location Location::operator/=(float other)
{
	return Location{ X / other, Y / other, Z / other };
}
Location Location::operator*(float other)
{
	return Location{ other * X, other * Y, other * Z };

}
Location Location::operator/(float other)
{
	return Location{ X / other, Y / other, Z / other };
}