#pragma once
#include <iostream>
#include "vector2int.hpp"

struct Vector2Int;

/// @brief A representation of a 2D vector
struct Vector2
{
    float x, y;

    //* Constructors

    Vector2();
    Vector2(float X, float Y);

    Vector2(const Vector2 &other);

    //* Non-static methods

    /// @brief Calculates the magnitude squared of the vector ( equal to Dot(v,v) )
    inline float SqrMagnitude() const { return x * x + y * y; }
    /// @brief Calculates the magnitude of the vector
    float Magnitude() const;

    /// @brief Returns a normalized copy of the vector
    Vector2 Normalized() const;
    /// @brief Normalizes the vector
    void Normalize();

    /// @brief Calculates the dot product between this vector and `other`
    float Dot(const Vector2 &other) const;

    /// @brief Multiplies this vector with `other` component-wise
    void Scale(const Vector2 &other);

    //* Conversion

    explicit operator Vector2Int() const;

    //* Math operators

    Vector2 operator+(const Vector2 &other) const;
    Vector2 operator-(const Vector2 &other) const;
    Vector2 operator*(const float &scalar) const;
    Vector2 operator/(const float &scalar) const;

    Vector2 &operator+=(const Vector2 &other);
    Vector2 &operator-=(const Vector2 &other);
    Vector2 &operator*=(const float &scalar);
    Vector2 &operator/=(const float &scalar);

    friend Vector2 operator*(const float &scalar, const Vector2 &vec);

    //* Other operators

    inline bool operator==(const Vector2 &other) const { return (x == other.x) && (y == other.y); }
    inline bool operator!=(const Vector2 &other) const { return (x != other.x) || (y != other.y); }

    friend std::ostream &operator<<(std::ostream &os, const Vector2 &vec);

    //* Static methods

    /// @brief Calculates the euclidian distance between `a` and `b`
    static float Distance(const Vector2 &a, const Vector2 &b);
    /// @brief Calculates the square of the distance between `a` and `b`
    static float SqrDistance(const Vector2 &a, const Vector2 &b);
    /// @brief Calculates the dot product of `a` and `b`
    static float Dot(const Vector2 &a, const Vector2 &b);

    /// @brief Returns a clamped copy of `x` between `min` and `max`
    static Vector2 Clamp(const Vector2 &vec, const Vector2 &min, const Vector2 &max);

    /// @brief Linearly interpolates between `a` and `b` by `t`, without clamping the result
    static Vector2 LerpUnclamped(const Vector2 &a, const Vector2 &b, const float t);

    /// @brief Linearly interpolates between `a` and `b` by `t`
    /// @note If t is 0 or 1, the function returns `a` and `b` respectively
    static Vector2 Lerp(const Vector2 &a, const Vector2 &b, const float t);

    /// @brief Returns a copy of the vector with it's magnitude clamped to maxLength
    static Vector2 ClampMagnitude(const Vector2 &vec, float maxLength);

    /// @brief Returns a copy of the vector rotated 90 degrees anti-clockwise (trigonometric positive axis)
    static inline Vector2 Perpendicular(const Vector2 &vec);

    /// @brief Multiplies two vectors component-wise
    static Vector2 Scale(const Vector2 &a, const Vector2 &b);

    /// @brief Returns a component-wise minimum between `a` and `b`
    static Vector2 Min(const Vector2 &a, const Vector2 &b);
    /// @brief Returns a component-wise maximum between `a` and `b`
    static Vector2 Max(const Vector2 &a, const Vector2 &b);

    //* Literals

    /// @brief Literal representation of Vector2(0,0)
    static const Vector2 Zero;
    /// @brief Literal representation of Vector2(1,1)
    static const Vector2 One;
    /// @brief Literal representation of Vector2(1,0)
    static const Vector2 Right;
    /// @brief Literal representation of Vector2(-1,0)
    static const Vector2 Left;
    /// @brief Literal representation of Vector2(0,1)
    static const Vector2 Up;
    /// @brief Literal representation of Vector2(0,-1)
    static const Vector2 Down;
};