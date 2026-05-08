#include "matrix3x3.hpp"

Vec3 Vec3::point(float px, float py)
{
    return Vec3{px, py, 1.0f};
}

Vec3 Vec3::direction(float dx, float dy)
{
    return Vec3{dx, dy, 0.0f};
}

Matrix3x3 Matrix3x3::identity()
{
    return Matrix3x3{1.0f, 0.0f, 0.0f,
                     0.0f, 1.0f, 0.0f,
                     0.0f, 0.0f, 1.0f};
}

Matrix3x3 Matrix3x3::translation(float tx, float ty)
{
    return Matrix3x3{1.0f, 0.0f, 0.0f,
                     0.0f, 1.0f, 0.0f,
                     tx,   ty,   1.0f};
}

Matrix3x3 Matrix3x3::rotation(float degrees)
{
    float rad = degrees * 0.01745329252f;
    float c = std::cos(rad);
    float s = std::sin(rad);

    return Matrix3x3{c,  s,  0.0f,
                     -s, c, 0.0f,
                     0.0f, 0.0f, 1.0f};
}

Matrix3x3 Matrix3x3::scaling(float sx, float sy)
{
    return Matrix3x3{sx,  0.0f, 0.0f,
                     0.0f, sy,  0.0f,
                     0.0f, 0.0f, 1.0f};
}

Matrix3x3 Matrix3x3::shear(float shx, float shy)
{
    return Matrix3x3{1.0f, shy, 0.0f,
                     shx, 1.0f, 0.0f,
                     0.0f, 0.0f, 1.0f};
}

Matrix3x3 Matrix3x3::reflection(bool reflectX, bool reflectY)
{
    float sx = reflectY ? -1.0f : 1.0f;
    float sy = reflectX ? -1.0f : 1.0f;
    return Matrix3x3::scaling(sx, sy);
}

Matrix3x3 Matrix3x3::reflectionOrigin()
{
    return Matrix3x3::scaling(-1.0f, -1.0f);
}

Matrix3x3 Matrix3x3::reflectionYEqualsX()
{
    return Matrix3x3{0.0f, 1.0f, 0.0f,
                     1.0f, 0.0f, 0.0f,
                     0.0f, 0.0f, 1.0f};
}

Matrix3x3 Matrix3x3::fromMat3(const Mat3& value)
{
    Matrix3x3 out;
    for (int i = 0; i < 9; ++i)
    {
        out.m[i] = value.m[i];
    }
    return out;
}

Matrix3x3 Matrix3x3::multiply(const Matrix3x3& a, const Matrix3x3& b)
{
    Matrix3x3 result = Matrix3x3::identity();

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

Vec3 Matrix3x3::apply(const Vec3& v) const
{
    Vec3 out;
    out.x = m[0] * v.x + m[3] * v.y + m[6] * v.w;
    out.y = m[1] * v.x + m[4] * v.y + m[7] * v.w;
    out.w = m[2] * v.x + m[5] * v.y + m[8] * v.w;
    return out;
}

Vec2 Matrix3x3::applyToPoint(const Vec2& v) const
{
    Vec3 out = apply(Vec3::point(v.x, v.y));
    if (out.w != 0.0f)
    {
        return Vec2{out.x / out.w, out.y / out.w};
    }
    return Vec2{out.x, out.y};
}

Mat3 Matrix3x3::toMat3() const
{
    Mat3 out;
    for (int i = 0; i < 9; ++i)
    {
        out.m[i] = m[i];
    }
    return out;
}
