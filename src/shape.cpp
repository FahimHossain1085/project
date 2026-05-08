#include "shape.hpp"
#include "matrix3x3.hpp"

Shape::Shape(ShapeType type)
    : m_type(type)
{
}

ShapeType Shape::type() const
{
    return m_type;
}

void Shape::setId(int id)
{
    m_id = id;
}

int Shape::id() const
{
    return m_id;
}

void Shape::setColor(const Vec4& color)
{
    m_color = color;
}

const Vec4& Shape::color() const
{
    return m_color;
}

void Shape::setPointSize(float size)
{
    m_pointSize = size;
}

float Shape::pointSize() const
{
    return m_pointSize;
}

void Shape::setSelected(bool selected)
{
    m_selected = selected;
}

bool Shape::selected() const
{
    return m_selected;
}

void Shape::setTransform(const Mat3& transform)
{
    m_transform = transform;
}

void Shape::setTransform(const Matrix3x3& transform)
{
    m_transform = transform.toMat3();
}

void Shape::setTransform(const TransformChain& chain)
{
    m_transform = chain.compose().toMat3();
}

const Mat3& Shape::transform() const
{
    return m_transform;
}

void Shape::resetTransform()
{
    m_transform = Mat3::identity();
}

void Shape::translate(float tx, float ty)
{
    Matrix3x3 current = Matrix3x3::fromMat3(m_transform);
    Matrix3x3 next = Matrix3x3::multiply(Matrix3x3::translation(tx, ty), current);
    m_transform = next.toMat3();
}

void Shape::rotate(float degrees)
{
    Matrix3x3 current = Matrix3x3::fromMat3(m_transform);
    Matrix3x3 next = Matrix3x3::multiply(Matrix3x3::rotation(degrees), current);
    m_transform = next.toMat3();
}

void Shape::rotateAround(const Vec2& pivot, float degrees)
{
    Matrix3x3 current = Matrix3x3::fromMat3(m_transform);
    Matrix3x3 toOrigin = Matrix3x3::translation(-pivot.x, -pivot.y);
    Matrix3x3 back = Matrix3x3::translation(pivot.x, pivot.y);
    Matrix3x3 rotation = Matrix3x3::rotation(degrees);
    Matrix3x3 chained = Matrix3x3::multiply(back, Matrix3x3::multiply(rotation, toOrigin));
    Matrix3x3 next = Matrix3x3::multiply(chained, current);
    m_transform = next.toMat3();
}

void Shape::scale(float sx, float sy)
{
    Matrix3x3 current = Matrix3x3::fromMat3(m_transform);
    Matrix3x3 next = Matrix3x3::multiply(Matrix3x3::scaling(sx, sy), current);
    m_transform = next.toMat3();
}

void Shape::scaleAround(const Vec2& pivot, float sx, float sy)
{
    Matrix3x3 current = Matrix3x3::fromMat3(m_transform);
    Matrix3x3 toOrigin = Matrix3x3::translation(-pivot.x, -pivot.y);
    Matrix3x3 back = Matrix3x3::translation(pivot.x, pivot.y);
    Matrix3x3 scale = Matrix3x3::scaling(sx, sy);
    Matrix3x3 chained = Matrix3x3::multiply(back, Matrix3x3::multiply(scale, toOrigin));
    Matrix3x3 next = Matrix3x3::multiply(chained, current);
    m_transform = next.toMat3();
}

void Shape::reflectX()
{
    Matrix3x3 current = Matrix3x3::fromMat3(m_transform);
    Matrix3x3 next = Matrix3x3::multiply(Matrix3x3::reflection(true, false), current);
    m_transform = next.toMat3();
}

void Shape::reflectY()
{
    Matrix3x3 current = Matrix3x3::fromMat3(m_transform);
    Matrix3x3 next = Matrix3x3::multiply(Matrix3x3::reflection(false, true), current);
    m_transform = next.toMat3();
}

void Shape::reflectOrigin()
{
    Matrix3x3 current = Matrix3x3::fromMat3(m_transform);
    Matrix3x3 next = Matrix3x3::multiply(Matrix3x3::reflectionOrigin(), current);
    m_transform = next.toMat3();
}

void Shape::reflectYEqualsX()
{
    Matrix3x3 current = Matrix3x3::fromMat3(m_transform);
    Matrix3x3 next = Matrix3x3::multiply(Matrix3x3::reflectionYEqualsX(), current);
    m_transform = next.toMat3();
}

void Shape::shear(float shx, float shy)
{
    Matrix3x3 current = Matrix3x3::fromMat3(m_transform);
    Matrix3x3 next = Matrix3x3::multiply(Matrix3x3::shear(shx, shy), current);
    m_transform = next.toMat3();
}

std::vector<Vec2> Shape::applyTransform(const std::vector<Vec2>& points) const
{
    std::vector<Vec2> out;
    out.reserve(points.size());
    for (const Vec2& p : points)
    {
        out.push_back(m_transform.apply(p));
    }
    return out;
}

std::vector<Vec2> Shape::controlPoints() const
{
    return {};
}
