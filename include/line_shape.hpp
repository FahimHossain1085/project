#pragma once

#include "shape.hpp"
#include "algorithms.hpp"

class LineShape final : public Shape
{
public:
    LineShape(const Vec2& start, const Vec2& end, LineAlgorithm algorithm = LineAlgorithm::DDA);

    void setStart(const Vec2& start);
    void setEnd(const Vec2& end);
    void setAlgorithm(LineAlgorithm algorithm);

    const Vec2& start() const;
    const Vec2& end() const;
    LineAlgorithm algorithm() const;

    std::vector<Vec2> buildPoints() const override;
    std::vector<Vec2> controlPoints() const override;

private:
    Vec2 m_start;
    Vec2 m_end;
    LineAlgorithm m_algorithm;
};
