#include "vector2.hpp"
#include "math.hpp"

//* ------------------------------------ Constructors ---------------------------------------------------

Vector2::Vector2() : x(0), y(0) {}

Vector2::Vector2(float X, float Y) : x(X), y(Y) {}

Vector2::Vector2(const Vector2 &other) : x(other.x), y(other.y) {}

//* ----------------------------------- Non static methods ----------------------------------------------

float Vector2::Magnitude() const { return Math::Sqrt(SqrMagnitude()); }

Vector2 Vector2::Normalized() const
{
    return Math::q_inverse_sqrt(SqrMagnitude()) * Vector2{x, y};
}

float Vector2::Dot(const Vector2 &other) const { return x * other.x + y * other.y; }

//* ------------------------------------ Conversions ----------------------------------------------------

Vector2::operator Vector2Int() const
{
    return Vector2Int{(int)Math::Round(x), (int)Math::Round(y)};
}

//* ----------------------------------- Math operators --------------------------------------------------

Vector2 Vector2::operator+(const Vector2 &other) const { return Vector2{x + other.x, y + other.y}; }
Vector2 Vector2::operator-(const Vector2 &other) const { return Vector2{x - other.x, y - other.y}; }
Vector2 Vector2::operator*(const float &scalar) const { return Vector2{x * scalar, y * scalar}; }
Vector2 Vector2::operator/(const float &scalar) const { return Vector2{x / scalar, y / scalar}; }

Vector2 &Vector2::operator+=(const Vector2 &other)
{
    x += other.x;
    y += other.y;
    return *this;
}

Vector2 &Vector2::operator-=(const Vector2 &other)
{
    x -= other.x;
    y -= other.y;
    return *this;
}

Vector2 operator*(const float &scalar, const Vector2 &vec)
{
    return Vector2{scalar * vec.x, scalar * vec.y};
}

Vector2 &Vector2::operator*=(const float &scalar)
{
    x *= scalar;
    y *= scalar;
    return *this;
}

Vector2 &Vector2::operator/=(const float &scalar)
{
    x /= scalar;
    y /= scalar;
    return *this;
}

std::ostream &operator<<(std::ostream &os, const Vector2 &vec)
{
    os << "Vector2< " << vec.x << ", " << vec.y << " >";
    return os;
}

//* -------------------------------------------------- Static Methods ---------------------------------------------

float Vector2::SqrDistance(const Vector2 &a, const Vector2 &b)
{
    return (a - b).SqrMagnitude();
}

float Vector2::Distance(const Vector2 &a, const Vector2 &b)
{
    return (a - b).Magnitude();
}

float Vector2::Dot(const Vector2 &a, const Vector2 &b)
{
    return a.x * b.x + a.y * b.y;
}

Vector2 Vector2::Clamp(const Vector2 &vec, const Vector2 &min, const Vector2 &max)
{
    return Vector2{Math::Clamp(vec.x, min.x, max.x), Math::Clamp(vec.y, min.y, max.y)};
}

Vector2 Vector2::LerpUnclamped(const Vector2 &a, const Vector2 &b, const float t)
{
    return (1 - t) * a + t * b;
}

Vector2 Vector2::Lerp(const Vector2 &a, const Vector2 &b, const float t)
{
    return Clamp(LerpUnclamped(a, b, t), a, b);
}

Vector2 Vector2::ClampMagnitude(const Vector2 &vec, float maxLength)
{
    if (vec.SqrMagnitude() <= maxLength)
        return Vector2(vec);

    return Vector2(vec).Normalized() * maxLength;
}

inline Vector2 Vector2::Perpendicular(const Vector2 &vec) { return Vector2{-vec.y, vec.x}; }

Vector2 Vector2::Scale(const Vector2 &a, const Vector2 &b)
{
    return Vector2{a.x * b.x, a.y * b.y};
}

Vector2 Vector2::Min(const Vector2 &a, const Vector2 &b)
{
    return Vector2{Math::Min(a.x, b.x), Math::Min(a.y, b.y)};
}

Vector2 Vector2::Max(const Vector2 &a, const Vector2 &b)
{
    return Vector2{Math::Max(a.x, b.x), Math::Max(a.y, b.y)};
}

//* ------------------------------------------------------ Static Member Initialization ----------------------------------

const Vector2 Vector2::Zero = {0, 0};
const Vector2 Vector2::One = {1, 1};
const Vector2 Vector2::Right = {1, 0};
const Vector2 Vector2::Left = {-1, 0};
const Vector2 Vector2::Up = {0, 1};
const Vector2 Vector2::Down = {0, -1};