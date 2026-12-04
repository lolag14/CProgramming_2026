#pragma once

class KVector2
{
public:
    double x;
    double y;

    KVector2();
    KVector2(double x_, double y_);

    double LengthSquared() const;
    double Length() const;
    double Dot(const KVector2& other) const;
    KVector2 Normalized() const;

    KVector2 operator+(const KVector2& other) const;
    KVector2 operator-(const KVector2& other) const;
    KVector2 operator*(double scalar) const;
};

KVector2 operator*(double scalar, const KVector2& vector);
