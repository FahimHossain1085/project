#include "circle_shape.hpp"
#include <algorithm>

CircleShape::CircleShape(const Vec2& center, int radius)
    : Shape(ShapeType::Circle),
      m_center(center),
      m_radius(std::max(1, radius))
{
}

void CircleShape::setCenter(const Vec2& center)
{
    m_center = center;
}

void CircleShape::setRadius(int radius)
{
    m_radius = std::max(1, radius);
}

const Vec2& CircleShape::center() const
{
    return m_center;
}

int CircleShape::radius() const
{
    return m_radius;
}

std::vector<Vec2> CircleShape::buildPoints() const
{
    std::vector<Vec2> points = MidpointCircle::generate(m_center, m_radius);
    return applyTransform(points);
}

std::vector<Vec2> CircleShape::controlPoints() const
{
    Vec2 edge{m_center.x + static_cast<float>(m_radius), m_center.y};
    return {m_center, edge};
}
