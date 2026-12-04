#pragma once

#include "../vectors/KVector2.h"

class KMatrix2
{
public:
    double _11;
    double _12;
    double _21;
    double _22;

    KMatrix2();
    KMatrix2(double m11, double m12, double m21, double m22);

    void Set(double m11, double m12, double m21, double m22);
    void SetIdentity();
    void SetRotation(double theta);
    void SetShear(double horizontalShear, double verticalShear);
    bool GetBasis(KVector2& basis, int basisIndexFrom0) const;

    KMatrix2 operator*(double scalar) const;
};

KMatrix2 operator*(double scalar, const KMatrix2& matrix);
KMatrix2 operator*(const KMatrix2& left, const KMatrix2& right);
KVector2 operator*(const KMatrix2& matrix, const KVector2& vector);
KVector2 operator*(const KVector2& vector, const KMatrix2& matrix);
