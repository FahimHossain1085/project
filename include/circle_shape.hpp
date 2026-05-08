#pragma once

#include "shape.hpp"
#include "algorithms.hpp"

class CircleShape final : public Shape
{
public:
    CircleShape(const Vec2& center, int radius);

    void setCenter(const Vec2& center);
    void setRadius(int radius);

    const Vec2& center() const;
    int radius() const;

    std::vector<Vec2> buildPoints() const override;
    std::vector<Vec2> controlPoints() const override;

private:
    Vec2 m_center;
    int m_radius;
};
