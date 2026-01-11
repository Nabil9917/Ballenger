#include "vector.h"
#include <assert.h>
#include <math.h>

#define EPSILON 1e-6

Vector::Vector(float x, float y, float z)
    : X(x), Y(y), Z(z)
{
}

Vector::Vector()
    : X(0.0f), Y(0.0f), Z(0.0f)
{
}

float Vector::dot(const Vector& v) const
{
    return (X * v.X + Y * v.Y + Z * v.Z);
}

Vector Vector::cross(const Vector& v) const
{
    return Vector(Y * v.Z - Z * v.Y, Z * v.X - X * v.Z, X * v.Y - Y * v.X);
}

Vector Vector::operator+(const Vector& v) const
{
    return Vector(X + v.X, Y + v.Y, Z + v.Z);
}


Vector Vector::operator-(const Vector& v) const
{
    return Vector(X - v.X, Y - v.Y, Z - v.Z);
}


Vector& Vector::operator-=(const Vector& v)
{
    X -= v.X;
    Y -= v.Y;
    Z -= v.Z;
    return *this;
}

Vector Vector::operator*(float c) const
{
    return Vector(X * c, Y * c, Z * c);
}


Vector& Vector::operator*=(float scalar)
{
    X *= scalar;
    Y *= scalar;
    Z *= scalar;
    return *this;
}

Vector Vector::operator-() const
{
    return Vector(-X, -Y, -Z);
}

Vector& Vector::operator+=(const Vector& v)
{
    X += v.X;
    Y += v.Y;
    Z += v.Z;
    return *this;
}

Vector& Vector::normalize()
{
    float len = length();
    if (len != 0.0f)
    {
        X /= len;
        Y /= len;
        Z /= len;
    }
    return *this;
}

float Vector::length() const
{
    return sqrt(X * X + Y * Y + Z * Z);
}

float Vector::lengthSquared() const
{
    return X * X + Y * Y + Z * Z;
}

Vector Vector::reflection(const Vector& normal) const
{
    return (*this) - (normal * 2.0f * (*this).dot(normal));
}


bool Vector::triangleIntersection(const Vector& d, const Vector& a, const Vector& b, const Vector& c, float& s) const
{
    Vector N = (b - a).cross(c - a).normalize();
    float dest = N.dot(a);
    s = (dest - N.dot(*this)) / N.dot(d);
    // liegt ausserhalb
    if (s < 0) {
        s = -1 * s;
    }

    Vector p = *this + d * s;

    float flaecheABC = (b - a).cross(c - a).length() / 2.0f;

    float flaecheABP = (b - a).cross(p - a).length() / 2.0f;
    float flaecheACP = (c - b).cross(p - b).length() / 2.0f;
    float flaecheBCP = (a - c).cross(p - c).length() / 2.0f;

    if ((flaecheABP + flaecheACP + flaecheBCP) <= EPSILON + flaecheABC) {
        return true;
    }

    return false;
}


