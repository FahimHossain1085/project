#pragma once

#include "matrix3x3.hpp"

class Transform2D
{
public:
    Transform2D();

    static Transform2D identity();

    Transform2D& translate(float tx, float ty);
    Transform2D& rotate(float degrees);
    Transform2D& scale(float sx, float sy);
    Transform2D& shear(float shx, float shy);
    Transform2D& reflect(bool reflectX, bool reflectY);

    const Matrix3x3& matrix() const;
    Vec2 applyToPoint(const Vec2& v) const;

private:
    Matrix3x3 m_matrix;
};
