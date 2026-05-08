#include "transform2d.hpp"

Transform2D::Transform2D()
    : m_matrix(Matrix3x3::identity())
{
}

Transform2D Transform2D::identity()
{
    return Transform2D();
}

Transform2D& Transform2D::translate(float tx, float ty)
{
    // Post-multiply so calls apply in the order written.
    m_matrix = Matrix3x3::multiply(m_matrix, Matrix3x3::translation(tx, ty));
    return *this;
}

Transform2D& Transform2D::rotate(float degrees)
{
    m_matrix = Matrix3x3::multiply(m_matrix, Matrix3x3::rotation(degrees));
    return *this;
}

Transform2D& Transform2D::scale(float sx, float sy)
{
    m_matrix = Matrix3x3::multiply(m_matrix, Matrix3x3::scaling(sx, sy));
    return *this;
}

Transform2D& Transform2D::shear(float shx, float shy)
{
    m_matrix = Matrix3x3::multiply(m_matrix, Matrix3x3::shear(shx, shy));
    return *this;
}

Transform2D& Transform2D::reflect(bool reflectX, bool reflectY)
{
    m_matrix = Matrix3x3::multiply(m_matrix, Matrix3x3::reflection(reflectX, reflectY));
    return *this;
}

const Matrix3x3& Transform2D::matrix() const
{
    return m_matrix;
}

Vec2 Transform2D::applyToPoint(const Vec2& v) const
{
    return m_matrix.applyToPoint(v);
}
