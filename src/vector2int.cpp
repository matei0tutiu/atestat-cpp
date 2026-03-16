#include "vector2int.hpp"
#include "math.hpp"

//* --------------------------- Constructors --------------------------------------------

Vector2Int::Vector2Int() : x(0), y(0) {}

Vector2Int::Vector2Int(int X, int Y) : x(X), y(Y) {}

//* --------------------------- Non Static Methods ---------------------------------------

float Vector2Int::Magnitude() { return Math::Sqrt(SqrMagnitude()); }

int Vector2Int::Dot(const Vector2Int &other) { return x * other.x + y * other.y; }

Vector2Int &Vector2Int::Scale(const Vector2Int &other)
{
    x *= other.x;
    y *= other.y;
    return *this;
}

//* ------------------------------- Conversions ------------------------------------------

Vector2Int::operator Vector2() const
{
    return Vector2{(float)x, (float)y};
}

//* ------------------------------- Math operators ---------------------------------------

Vector2Int Vector2Int::operator+(const Vector2Int &other) const { return Vector2Int{x + other.x, y + other.y}; }
Vector2Int Vector2Int::operator-(const Vector2Int &other) const { return Vector2Int{x - other.x, y - other.y}; }
Vector2Int Vector2Int::operator*(const int &scalar) const { return Vector2Int{x * scalar, y * scalar}; }

Vector2Int &Vector2Int::operator+=(const Vector2Int &other)
{
    x += other.x;
    y += other.y;
    return *this;
}

Vector2Int &Vector2Int::operator-=(const Vector2Int &other)
{
    x -= other.x;
    y -= other.y;
    return *this;
}

Vector2Int &Vector2Int::operator*=(const float &scalar)
{
    x *= scalar;
    y *= scalar;
    return *this;
}

//* ------------------------- ostream operator ------------------------

std::ostream &operator<<(std::ostream &os, const Vector2Int &vec)
{
    os << "Vector2Int< " << vec.x << ", " << vec.y << " >";
    return os;
}

//* ------------------------- Static Methods --------------------------

int Vector2Int::SqrDistance(const Vector2Int &a, const Vector2Int &b)
{
    return (a - b).SqrMagnitude();
}

float Vector2Int::Distance(const Vector2Int &a, const Vector2Int &b)
{
    return (a - b).Magnitude();
}

int Vector2Int::Dot(const Vector2Int &a, const Vector2Int &b)
{
    return a.x * b.x + a.y * b.y;
}

Vector2Int Vector2Int::Perpendicular(const Vector2Int &vec)
{
    return Vector2Int{-vec.y, vec.x};
}

Vector2Int Vector2Int::Scale(const Vector2Int &a, const Vector2Int &b)
{
    return Vector2Int{a.x * b.x, a.y * b.y};
}

Vector2Int Vector2Int::Min(const Vector2Int &a, const Vector2Int &b)
{
    return Vector2Int{Math::Min(a.x, b.x), Math::Min(a.y, b.y)};
}

Vector2Int Vector2Int::Max(const Vector2Int &a, const Vector2Int &b)
{
    return Vector2Int{Math::Max(a.x, b.x), Math::Max(a.y, b.y)};
}

const Vector2Int Vector2Int::Zero = {0, 0};
const Vector2Int Vector2Int::One = {1, 1};
const Vector2Int Vector2Int::Right = {1, 0};
const Vector2Int Vector2Int::Left = {-1, 0};
const Vector2Int Vector2Int::Up = {0, 1};
const Vector2Int Vector2Int::Down = {0, -1};