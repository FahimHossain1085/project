#include "line_shape.hpp"

LineShape::LineShape(const Vec2& start, const Vec2& end, LineAlgorithm algorithm)
    : Shape(ShapeType::Line),
      m_start(start),
      m_end(end),
      m_algorithm(algorithm)
{
}

void LineShape::setStart(const Vec2& start)
{
    m_start = start;
}

void LineShape::setEnd(const Vec2& end)
{
    m_end = end;
}

void LineShape::setAlgorithm(LineAlgorithm algorithm)
{
    m_algorithm = algorithm;
}

const Vec2& LineShape::start() const
{
    return m_start;
}

const Vec2& LineShape::end() const
{
    return m_end;
}

LineAlgorithm LineShape::algorithm() const
{
    return m_algorithm;
}

std::vector<Vec2> LineShape::buildPoints() const
{
    std::vector<Vec2> points;

    switch (m_algorithm)
    {
        case LineAlgorithm::DDA:
            points = DdaLine::generate(m_start, m_end);
            break;
        case LineAlgorithm::Bresenham:
            points = BresenhamLine::generate(m_start, m_end);
            break;
    }

    return applyTransform(points);
}

std::vector<Vec2> LineShape::controlPoints() const
{
    return {m_start, m_end};
}
