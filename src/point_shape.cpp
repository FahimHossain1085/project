#include "point_shape.hpp"

PointShape::PointShape(const Vec2& position)
    : Shape(ShapeType::Point),
      m_position(position)
{
}

void PointShape::setPosition(const Vec2& position)
{
    m_position = position;
}

const Vec2& PointShape::position() const
{
    return m_position;
}

std::vector<Vec2> PointShape::buildPoints() const
{
    std::vector<Vec2> points;
    points.push_back(m_position);
    return applyTransform(points);
}

std::vector<Vec2> PointShape::controlPoints() const
{
    return {m_position};
}
