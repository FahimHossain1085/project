#include "math2d.hpp"

Mat3 Mat3::identity()
{
    return Mat3{1.0f, 0.0f, 0.0f,
                0.0f, 1.0f, 0.0f,
                0.0f, 0.0f, 1.0f};
}

Mat3 Mat3::translation(float tx, float ty)
{
    return Mat3{1.0f, 0.0f, 0.0f,
                0.0f, 1.0f, 0.0f,
                tx,   ty,   1.0f};
}

Mat3 Mat3::rotation(float degrees)
{
    float rad = degrees * 0.01745329252f;
    float c = std::cos(rad);
    float s = std::sin(rad);

    return Mat3{c,  s,  0.0f,
                -s, c,  0.0f,
                0.0f, 0.0f, 1.0f};
}

Mat3 Mat3::scaling(float sx, float sy)
{
    return Mat3{sx,  0.0f, 0.0f,
                0.0f, sy,  0.0f,
                0.0f, 0.0f, 1.0f};
}

Mat3 Mat3::shear(float shx, float shy)
{
    return Mat3{1.0f, shy, 0.0f,
                shx,  1.0f, 0.0f,
                0.0f, 0.0f, 1.0f};
}

Mat3 Mat3::reflection(bool reflectX, bool reflectY)
{
    float sx = reflectY ? -1.0f : 1.0f;
    float sy = reflectX ? -1.0f : 1.0f;
    return Mat3::scaling(sx, sy);
}

Mat3 Mat3::multiply(const Mat3& a, const Mat3& b)
{
    Mat3 result = Mat3::identity();

    for (int col = 0; col < 3; ++col)
    {
        for (int row = 0; row < 3; ++row)
        {
            result.m[col * 3 + row] =
                a.m[0 * 3 + row] * b.m[col * 3 + 0] +
                a.m[1 * 3 + row] * b.m[col * 3 + 1] +
                a.m[2 * 3 + row] * b.m[col * 3 + 2];
        }
    }

    return result;
}

Vec2 Mat3::apply(const Vec2& v) const
{
    Vec2 out;
    out.x = m[0] * v.x + m[3] * v.y + m[6];
    out.y = m[1] * v.x + m[4] * v.y + m[7];
    return out;
}
