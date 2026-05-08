#pragma once

#include <cmath>
#include "math2d.hpp"

struct Vec3
{
    float x;
    float y;
    float w;

    static Vec3 point(float px, float py);
    static Vec3 direction(float dx, float dy);
};

class Matrix3x3
{
public:
    float m[9];

    static Matrix3x3 identity();
    static Matrix3x3 translation(float tx, float ty);
    static Matrix3x3 rotation(float degrees);
    static Matrix3x3 scaling(float sx, float sy);
    static Matrix3x3 shear(float shx, float shy);
    static Matrix3x3 reflection(bool reflectX, bool reflectY);
    static Matrix3x3 reflectionOrigin();
    static Matrix3x3 reflectionYEqualsX();
    static Matrix3x3 fromMat3(const Mat3& value);

    static Matrix3x3 multiply(const Matrix3x3& a, const Matrix3x3& b);

    Vec3 apply(const Vec3& v) const;
    Vec2 applyToPoint(const Vec2& v) const;
    Mat3 toMat3() const;
};
