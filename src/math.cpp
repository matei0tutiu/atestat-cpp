#include "math.hpp"
#include <iostream>

//* ----------------------------- Float Math ----------------------------------------------------

float Math::Clamp(float x, float min, float max)
{
    if (x < min)
        return min;
    if (x > max)
        return max;

    return x;
}

float Math::Lerp(float a, float b, float t) { return Clamp(LerpUnclamped(a, b, t), a, b); }

float Math::InverseLerp(float x, float a, float b)
{
    if (a == b)
        return x - a;

    return (x - a) / (b - a);
}

float Math::q_inverse_sqrt(float x)
{
    if (x <= 0)
        throw std::runtime_error("Trying to take the inverse square root of a negative or zero number !");

    long i;
    float x2, y;
    const float threehalfs = 1.5F;

    x2 = x * 0.5F;
    y = x;
    i = *((long *)&y);
    i = 0x5f3759df - (i >> 1);
    y = *((float *)&i);
    y = y * (threehalfs - (x2 * y * y));
    y = y * (threehalfs - (x2 * y * y));
    y = y * (threehalfs - (x2 * y * y));

    return y;
}

float Math::Sqrt(float x)
{
    if (x < 0)
        throw std::runtime_error("Trying to take the square root of a negative number!");

    return x == 0 ? x : x * q_inverse_sqrt(x);
}

float Math::Round(float x)
{
    int floor = (int)x;
    int sign = x >= 0 ? 1 : -1;
    float frac = x - floor;

    bool round = sign > 0 ? (frac < 0.5) : (-frac < 0.5);

    return round ? floor : floor + sign;
}

//* ------------------------------------ Integer Math --------------------------------------------

int Math::Clamp(int x, int min, int max)
{
    if (x < min)
        return min;
    if (x > max)
        return max;

    return x;
}

static float q_inverse_sqrt(int x)
{
    if (x <= 0)
        throw std::runtime_error("Trying to take the inverse square root of a negative or zero number !");

    return q_inverse_sqrt((float)x);
}

float Math::Sqrt(int x)
{
    if (x < 0)
        throw std::runtime_error("Trying to take the square root of a negative number!");

    return x == 0
               ? x
               : Round(x) * q_inverse_sqrt(Round(x));
}
