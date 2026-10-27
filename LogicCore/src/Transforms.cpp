#include "Transforms.h"




// Vectors
Vector Vector::operator+=(Vector other)
{
	this->X += other.X;
	this->Y += other.Y;
	this->Z += other.Z;

	return *this;
}
Vector Vector::operator-=(Vector other)
{
	this->X -= other.X;
	this->Y -= other.Y;
	this->Z -= other.Z;

	return *this;
}
Vector Vector::operator*=(Vector other)
{
	this->X *= other.X;
	this->Y *= other.Y;
	this->Z *= other.Z;

	return *this;
}
Vector Vector::operator/=(Vector other)
{
	this->X /= other.X;
	this->Y /= other.Y;
	this->Z /= other.Z;

	return *this;
}


Vector Vector::operator+(Vector other)
{
	Vector result = *this;
	result += other;
	return result;
}
Vector Vector::operator-(Vector other)
{
	Vector result = *this;
	result -= other;
	return result;
}
Vector Vector::operator*(Vector other)
{
	Vector result = *this;
	result *= other;
	return result;
}
Vector Vector::operator/(Vector other)
{
	Vector result = *this;
	result /= other;
	return result;
}


Vector Vector::operator*=(float other)
{
	this->X *= other; this->Y *= other; this->Z *= other;
	return *this;

}
Vector Vector::operator/=(float other)
{
	this->X /= other; this->Y /= other; this->Z /= other;
	return *this;
}
Vector Vector::operator*(float other)
{
	Vector result = *this; return result *= other;

}
Vector Vector::operator/(float other)
{
	Vector result = *this; return result /= other;
}


// Location
Location Location::operator+=(Location other)
{
	this->X += other.X;
	this->Y += other.Y;
	this->Z += other.Z;

	return *this;
}
Location Location::operator-=(Location other)
{
	this->X -= other.X;
	this->Y -= other.Y;
	this->Z -= other.Z;

	return *this;
}
Location Location::operator*=(Location other)
{
	this->X *= other.X;
	this->Y *= other.Y;
	this->Z *= other.Z;

	return *this;
}
Location Location::operator/=(Location other)
{
	this->X /= other.X;
	this->Y /= other.Y;
	this->Z /= other.Z;
	
	return *this;
}


Location Location::operator+(Location other)
{
	Location result = *this;
	result += other;        
	return result;
}
Location Location::operator-(Location other)
{
	Location result = *this;
	result -= other;
	return result;
}
Location Location::operator*(Location other)
{
	Location result = *this;
	result *= other;
	return result;
}
Location Location::operator/(Location other)
{
	Location result = *this;
	result /= other;
	return result;
}


Location Location::operator*=(float other)
{
	this->X *= other; this->Y *= other; this->Z *= other;
	return *this;

}
Location Location::operator/=(float other)
{
	this->X /= other; this->Y /= other; this->Z /= other;
	return *this;
}
Location Location::operator*(float other)
{
	Location result = *this; return result *= other;

}
Location Location::operator/(float other)
{
	Location result = *this; return result /= other;
}






// Rotation
Rotation Rotation::operator+=(Rotation other)
{
	this->X += other.X;
	this->Y += other.Y;
	this->Z += other.Z;

	return *this;
}
Rotation Rotation::operator-=(Rotation other)
{
	this->X -= other.X;
	this->Y -= other.Y;
	this->Z -= other.Z;

	return *this;
}
Rotation Rotation::operator*=(Rotation other)
{
	this->X *= other.X;
	this->Y *= other.Y;
	this->Z *= other.Z;

	return *this;
}
Rotation Rotation::operator/=(Rotation other)
{
	this->X /= other.X;
	this->Y /= other.Y;
	this->Z /= other.Z;

	return *this;
}


Rotation Rotation::operator+(Rotation other)
{
	Rotation result = *this;
	result += other;
	return result;
}
Rotation Rotation::operator-(Rotation other)
{
	Rotation result = *this;
	result -= other;
	return result;
}
Rotation Rotation::operator*(Rotation other)
{
	Rotation result = *this;
	result *= other;
	return result;
}
Rotation Rotation::operator/(Rotation other)
{
	Rotation result = *this;
	result /= other;
	return result;
}


Rotation Rotation::operator*=(float other)
{
	this->X *= other; this->Y *= other; this->Z *= other;
	return *this;

}
Rotation Rotation::operator/=(float other)
{
	this->X /= other; this->Y /= other; this->Z /= other;
	return *this;
}
Rotation Rotation::operator*(float other)
{
	Rotation result = *this; return result *= other;

}
Rotation Rotation::operator/(float other)
{
	Rotation result = *this; return result /= other;
}



