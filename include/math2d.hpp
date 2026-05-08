#pragma once

#include <cmath>

struct Vec2
{
    float x;
    float y;
};

struct Vec4
{
    float r;
    float g;
    float b;
    float a;
};

struct Vec3
{
    float x;
    float y;
    float w;

    static Vec3 point(float px, float py);
    static Vec3 direction(float dx, float dy);
};

struct Mat3
{
    float m[9];

    static Mat3 identity();
    static Mat3 translation(float tx, float ty);
    static Mat3 rotation(float degrees);
    static Mat3 scaling(float sx, float sy);
    static Mat3 shear(float shx, float shy);
    static Mat3 reflection(bool reflectX, bool reflectY);
    static Mat3 reflectionOrigin();
    static Mat3 reflectionYEqualsX();
    static Mat3 fromMat3(const Mat3& value);

    static Mat3 multiply(const Mat3& a, const Mat3& b);
    Vec2 apply(const Vec2& v) const;
    Vec3 apply(const Vec3& v) const;
    Vec2 applyToPoint(const Vec2& v) const;
};
