#pragma once
#include "vector2.hpp"
#include <iostream>

struct Vector2;

struct Vector2Int
{
    int x, y;

    //* Constructors

    Vector2Int();
    Vector2Int(int X, int Y);

    //* Non-Static methods

    /// @brief Calculates the square magnitude of the vector
    inline int SqrMagnitude() { return x * x + y * y; }

    /// @brief Calculates the magnitude of the vector
    float Magnitude();

    /// @brief Calculates the dot product between the vector and `other`
    int Dot(const Vector2Int &other);

    /// @brief Multiplies this vector with `other` component-wise
    /// @returns Reference to `this`
    Vector2Int &Scale(const Vector2Int &other);

    //* Conversion

    explicit operator Vector2() const;

    //* Math operators

    Vector2Int operator+(const Vector2Int &other) const;
    Vector2Int operator-(const Vector2Int &other) const;
    Vector2Int operator*(const int &scalar) const;

    Vector2Int &operator+=(const Vector2Int &other);
    Vector2Int &operator-=(const Vector2Int &other);
    Vector2Int &operator*=(const float &scalar);

    friend Vector2Int operator*(const float &scalar, const Vector2Int &vec);

    //* Other operators

    inline bool operator==(const Vector2Int &other) const
    {
        return (x == other.x) && (y == other.y);
    }
    inline bool operator!=(const Vector2Int &other) const
    {
        return (x != other.x) || (y != other.y);
    };

    friend std::ostream &operator<<(std::ostream &os, const Vector2Int &vec);

    //* Static methods

    /// @brief Calculates the square of the distance between `a` and `b`
    static int SqrDistance(const Vector2Int &a, const Vector2Int &b);

    /// @brief Calculates the euclidian distance between `a` and `b`
    static float Distance(const Vector2Int &a, const Vector2Int &b);

    /// @brief Calculates the dot product between `a` and `b`
    static int Dot(const Vector2Int &a, const Vector2Int &b);

    /// @brief Returns a copy of the vector rotated 90 degrees anti-clockwise (trigonometric positive axis)
    static Vector2Int Perpendicular(const Vector2Int &vec);
    /// @brief Multiplies two vectors component-wise
    static Vector2Int Scale(const Vector2Int &a, const Vector2Int &b);

    /// @brief Returns a component-wise minimum between `a` and `b`
    static Vector2Int Min(const Vector2Int &a, const Vector2Int &b);
    /// @brief Returns a component-wise maximum between `a` and `b`
    static Vector2Int Max(const Vector2Int &a, const Vector2Int &b);

    //* Static initialization
    /// @brief Literal representation of Vector2Int(0,0)
    static const Vector2Int Zero;
    /// @brief Literal representation of Vector2Int(1,1)
    static const Vector2Int One;
    /// @brief Literal representation of Vector2Int(1,0)
    static const Vector2Int Right;
    /// @brief Literal representation of Vector2Int(-1,0)
    static const Vector2Int Left;
    /// @brief Literal representation of Vector2Int(0,1)
    static const Vector2Int Up;
    /// @brief Literal representation of Vector2Int(0,-1)
    static const Vector2Int Down;
};
