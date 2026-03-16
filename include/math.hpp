#pragma once

struct Math
{
    //* ---------------------------- Float Math ----------------------------------------------------------
    /// @brief Returns the absolute value of `x`
    static inline float Abs(float x) { return x >= 0 ? x : -x; };

    /// @brief Returns the minimum between `a` and `b`
    static inline float Min(float a, float b) { return a <= b ? a : b; };
    /// @brief Returns the maximum between `a` and `b`
    static inline float Max(float a, float b) { return a >= b ? a : b; };

    /// @brief Linearly interpolates between `a` and `b` by `t`
    static inline float LerpUnclamped(float a, float b, float t) { return (1 - t) * a + t * b; };
    /// @brief Calculates where a value sits between two points

    /// @brief Linearly interpolates between `a` and `b` by `t`
    /// @note Clamps the result between `a` and `b`
    static float Lerp(float a, float b, float t);

    static float InverseLerp(float x, float a, float b);

    /// @brief Clamps `x` between `min` and `max`
    static float Clamp(float x, float min, float max);

    /// @brief Calculates the square root of x
    static float Sqrt(float x);

    /// @brief Calculates 1 / sqrt(x) fast
    static float q_inverse_sqrt(float x);

    /// @brief Rounds the number to the closest integer value
    static float Round(float x);

    //* ------------------------------- Integer Math ------------------------------------------------

    /// @brief Returns the absolute value of `x`
    static inline int Abs(int x) { return x >= 0 ? x : -x; }

    /// @brief Returns the minimum between `a` and `b`
    static inline int Min(int a, int b) { return a <= b ? a : b; };
    /// @brief Returns the maximum between `a` and `b`
    static inline int Max(int a, int b) { return a >= b ? a : b; };

    /// @brief Clamps `x` between `min` and `max`
    static int Clamp(int x, int min, int max);

    /// @brief Calculates 1 / sqrt(x) fast
    static float q_inverse_sqrt(int x);

    /// @brief Calculates the square root of x
    static float Sqrt(int x);
};