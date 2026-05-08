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
    m_transform = transform;
}

void Shape::setTransform(const TransformChain& chain)
{
    m_transform = chain.compose();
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
    Mat3 next = Mat3::multiply(Mat3::translation(tx, ty), m_transform);
    m_transform = next;
}

void Shape::rotate(float degrees)
{
    Mat3 next = Mat3::multiply(Mat3::rotation(degrees), m_transform);
    m_transform = next;
}

void Shape::rotateAround(const Vec2& pivot, float degrees)
{
    Mat3 toOrigin = Mat3::translation(-pivot.x, -pivot.y);
    Mat3 back = Mat3::translation(pivot.x, pivot.y);
    Mat3 rotation = Mat3::rotation(degrees);
    Mat3 chained = Mat3::multiply(back, Mat3::multiply(rotation, toOrigin));
    Mat3 next = Mat3::multiply(chained, m_transform);
    m_transform = next;
}

void Shape::scale(float sx, float sy)
{
    Mat3 next = Mat3::multiply(Mat3::scaling(sx, sy), m_transform);
    m_transform = next;
}

void Shape::scaleAround(const Vec2& pivot, float sx, float sy)
{
    Mat3 toOrigin = Mat3::translation(-pivot.x, -pivot.y);
    Mat3 back = Mat3::translation(pivot.x, pivot.y);
    Mat3 scale = Mat3::scaling(sx, sy);
    Mat3 chained = Mat3::multiply(back, Mat3::multiply(scale, toOrigin));
    Mat3 next = Mat3::multiply(chained, m_transform);
    m_transform = next;
}

void Shape::reflectX()
{
    Mat3 next = Mat3::multiply(Mat3::reflection(true, false), m_transform);
    m_transform = next;
}

void Shape::reflectY()
{
    Mat3 next = Mat3::multiply(Mat3::reflection(false, true), m_transform);
    m_transform = next;
}

void Shape::reflectOrigin()
{
    Mat3 next = Mat3::multiply(Mat3::reflectionOrigin(), m_transform);
    m_transform = next;
}

void Shape::reflectYEqualsX()
{
    Mat3 next = Mat3::multiply(Mat3::reflectionYEqualsX(), m_transform);
    m_transform = next;
}

void Shape::shear(float shx, float shy)
{
    Mat3 next = Mat3::multiply(Mat3::shear(shx, shy), m_transform);
    m_transform = next;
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
