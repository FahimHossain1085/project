#pragma once

#include "shape.hpp"
#include "algorithms.hpp"

class PolygonShape : public Shape
{
public:
    PolygonShape();
    PolygonShape(const std::vector<Vec2>& vertices, LineAlgorithm algorithm = LineAlgorithm::Bresenham);

    void setVertices(const std::vector<Vec2>& vertices);
    const std::vector<Vec2>& vertices() const;

    void setAlgorithm(LineAlgorithm algorithm);
    LineAlgorithm algorithm() const;

    std::vector<Vec2> buildPoints() const override;
    std::vector<Vec2> controlPoints() const override;

protected:
    PolygonShape(ShapeType type, const std::vector<Vec2>& vertices, LineAlgorithm algorithm);

private:
    std::vector<Vec2> buildEdgePoints(const Vec2& a, const Vec2& b) const;

    std::vector<Vec2> m_vertices;
    LineAlgorithm m_algorithm = LineAlgorithm::Bresenham;
};

class TriangleShape final : public PolygonShape
{
public:
    TriangleShape(const Vec2& a, const Vec2& b, const Vec2& c, LineAlgorithm algorithm = LineAlgorithm::Bresenham);
};

class RectangleShape final : public PolygonShape
{
public:
    RectangleShape(const Vec2& minCorner, const Vec2& maxCorner, LineAlgorithm algorithm = LineAlgorithm::Bresenham);
};
