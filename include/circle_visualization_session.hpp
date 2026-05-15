#pragma once

#include <vector>
#include "math2d.hpp"

struct CircleStep
{
    int x = 0;
    int y = 0;
    int decision = 0;
    Vec2 basePoint{0.0f, 0.0f};
    std::vector<Vec2> symmetryPoints;
    std::vector<Vec2> allPoints;
};

class CircleVisualizationSession
{
public:
    void rebuild(const Vec2& center, int radius);

    const Vec2& center() const;
    int radius() const;
    const std::vector<CircleStep>& steps() const;
    const std::vector<Vec2>& outlinePoints() const;

    std::vector<Vec2> buildGeneratedPoints(std::size_t stepCount) const;
    std::vector<Vec2> buildBasePoints(std::size_t stepCount) const;
    std::vector<Vec2> buildSymmetryPoints(std::size_t stepCount) const;

private:
    Vec2 m_center{0.0f, 0.0f};
    int m_radius = 0;
    std::vector<CircleStep> m_steps;
    std::vector<Vec2> m_outlinePoints;
};
