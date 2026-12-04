#define _USE_MATH_DEFINES
#include "KMatrix2.h"
#include <cmath>

KMatrix2::KMatrix2()
{
    SetIdentity();
}

KMatrix2::KMatrix2(double m11, double m12, double m21, double m22)
    : _11(m11), _12(m12), _21(m21), _22(m22)
{
}

void KMatrix2::Set(double m11, double m12, double m21, double m22)
{
    _11 = m11;
    _12 = m12;
    _21 = m21;
    _22 = m22;
}

void KMatrix2::SetIdentity()
{
    Set(1.0, 0.0, 0.0, 1.0);
}

void KMatrix2::SetRotation(double theta)
{
    const double cosine = std::cos(theta);
    const double sine = std::sin(theta);
    Set(cosine, -sine, sine, cosine);
}

void KMatrix2::SetShear(double horizontalShear, double verticalShear)
{
    Set(1.0, horizontalShear, verticalShear, 1.0);
}

bool KMatrix2::GetBasis(KVector2& basis, int basisIndexFrom0) const
{
    if (basisIndexFrom0 == 0)
    {
        basis = KVector2(_11, _21);
        return true;
    }
    if (basisIndexFrom0 == 1)
    {
        basis = KVector2(_12, _22);
        return true;
    }
    return false;
}

KMatrix2 KMatrix2::operator*(double scalar) const
{
    return KMatrix2(_11 * scalar, _12 * scalar, _21 * scalar, _22 * scalar);
}

KMatrix2 operator*(double scalar, const KMatrix2& matrix)
{
    return matrix * scalar;
}

KMatrix2 operator*(const KMatrix2& left, const KMatrix2& right)
{
    return KMatrix2(
        left._11 * right._11 + left._12 * right._21,
        left._11 * right._12 + left._12 * right._22,
        left._21 * right._11 + left._22 * right._21,
        left._21 * right._12 + left._22 * right._22);
}

KVector2 operator*(const KMatrix2& matrix, const KVector2& vector)
{
    return KVector2(
        matrix._11 * vector.x + matrix._12 * vector.y,
        matrix._21 * vector.x + matrix._22 * vector.y);
}

KVector2 operator*(const KVector2& vector, const KMatrix2& matrix)
{
    return KVector2(
        vector.x * matrix._11 + vector.y * matrix._21,
        vector.x * matrix._12 + vector.y * matrix._22);
}
