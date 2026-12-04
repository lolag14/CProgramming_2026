#include "KVector2.h"
#include <cmath>

KVector2::KVector2() : x(0.0), y(0.0)
{
}

KVector2::KVector2(double x_, double y_) : x(x_), y(y_)
{
}

double KVector2::LengthSquared() const
{
    return x * x + y * y;
}

double KVector2::Length() const
{
    return std::sqrt(LengthSquared());
}

double KVector2::Dot(const KVector2& other) const
{
    return x * other.x + y * other.y;
}

KVector2 KVector2::Normalized() const
{
    const double length = Length();
    if (length == 0.0)
        return KVector2();
    return KVector2(x / length, y / length);
}

KVector2 KVector2::operator+(const KVector2& other) const
{
    return KVector2(x + other.x, y + other.y);
}

KVector2 KVector2::operator-(const KVector2& other) const
{
    return KVector2(x - other.x, y - other.y);
}

KVector2 KVector2::operator*(double scalar) const
{
    return KVector2(x * scalar, y * scalar);
}

KVector2 operator*(double scalar, const KVector2& vector)
{
    return vector * scalar;
}
