#include "polygon_shape.hpp"

PolygonShape::PolygonShape()
    : Shape(ShapeType::Polygon)
{
}

PolygonShape::PolygonShape(const std::vector<Vec2>& vertices, LineAlgorithm algorithm)
    : Shape(ShapeType::Polygon),
      m_vertices(vertices),
      m_algorithm(algorithm)
{
}

PolygonShape::PolygonShape(ShapeType type, const std::vector<Vec2>& vertices, LineAlgorithm algorithm)
    : Shape(type),
      m_vertices(vertices),
      m_algorithm(algorithm)
{
}

void PolygonShape::setVertices(const std::vector<Vec2>& vertices)
{
    m_vertices = vertices;
}

const std::vector<Vec2>& PolygonShape::vertices() const
{
    return m_vertices;
}

void PolygonShape::setAlgorithm(LineAlgorithm algorithm)
{
    m_algorithm = algorithm;
}

LineAlgorithm PolygonShape::algorithm() const
{
    return m_algorithm;
}

std::vector<Vec2> PolygonShape::buildPoints() const
{
    std::vector<Vec2> points;
    if (m_vertices.size() < 2)
    {
        return points;
    }

    for (size_t i = 0; i < m_vertices.size(); ++i)
    {
        const Vec2& a = m_vertices[i];
        const Vec2& b = m_vertices[(i + 1) % m_vertices.size()];
        std::vector<Vec2> edge = buildEdgePoints(a, b);
        if (!points.empty() && !edge.empty())
        {
            edge.erase(edge.begin());
        }
        points.insert(points.end(), edge.begin(), edge.end());
    }

    return applyTransform(points);
}

std::vector<Vec2> PolygonShape::controlPoints() const
{
    return m_vertices;
}

std::vector<Vec2> PolygonShape::buildEdgePoints(const Vec2& a, const Vec2& b) const
{
    switch (m_algorithm)
    {
        case LineAlgorithm::DDA:
            return DdaLine::generate(a, b);
        case LineAlgorithm::Bresenham:
            return BresenhamLine::generate(a, b);
    }

    return {};
}

TriangleShape::TriangleShape(const Vec2& a, const Vec2& b, const Vec2& c, LineAlgorithm algorithm)
    : PolygonShape(ShapeType::Triangle, std::vector<Vec2>{a, b, c}, algorithm)
{
}

RectangleShape::RectangleShape(const Vec2& minCorner, const Vec2& maxCorner, LineAlgorithm algorithm)
    : PolygonShape(ShapeType::Rectangle,
          std::vector<Vec2>{
              Vec2{minCorner.x, minCorner.y},
              Vec2{maxCorner.x, minCorner.y},
              Vec2{maxCorner.x, maxCorner.y},
              Vec2{minCorner.x, maxCorner.y}},
          algorithm)
{
}
