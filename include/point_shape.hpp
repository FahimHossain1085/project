#pragma once

#include "shape.hpp"

class PointShape final : public Shape
{
public:
    explicit PointShape(const Vec2& position);

    void setPosition(const Vec2& position);
    const Vec2& position() const;

    std::vector<Vec2> buildPoints() const override;
    std::vector<Vec2> controlPoints() const override;

private:
    Vec2 m_position;
};
