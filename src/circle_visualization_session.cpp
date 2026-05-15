#include "circle_visualization_session.hpp"

#include <algorithm>

namespace
{
    bool samePoint(const Vec2& a, const Vec2& b)
    {
        return a.x == b.x && a.y == b.y;
    }

    void addUnique(std::vector<Vec2>& points, const Vec2& p)
    {
        for (const Vec2& existing : points)
        {
            if (samePoint(existing, p))
            {
                return;
            }
        }
        points.push_back(p);
    }
}

void CircleVisualizationSession::rebuild(const Vec2& center, int radius)
{
    m_center = center;
    m_radius = std::max(0, radius);
    m_steps.clear();
    m_outlinePoints.clear();

    if (m_radius == 0)
    {
        CircleStep step;
        step.basePoint = center;
        step.allPoints.push_back(center);
        m_steps.push_back(std::move(step));
        m_outlinePoints.push_back(center);
        return;
    }

    int x = 0;
    int y = m_radius;
    int d = 1 - m_radius;

    auto addStep = [&](int sx, int sy, int decision)
    {
        CircleStep step;
        step.x = sx;
        step.y = sy;
        step.decision = decision;
        step.basePoint = Vec2{m_center.x + static_cast<float>(sx), m_center.y + static_cast<float>(sy)};

        addUnique(step.allPoints, step.basePoint);

        auto addSymPoint = [&](int ox, int oy)
        {
            Vec2 p{m_center.x + static_cast<float>(ox), m_center.y + static_cast<float>(oy)};
            if (!samePoint(p, step.basePoint))
            {
                addUnique(step.symmetryPoints, p);
            }
            addUnique(step.allPoints, p);
        };

        addSymPoint(sx, sy);
        addSymPoint(-sx, sy);
        addSymPoint(sx, -sy);
        addSymPoint(-sx, -sy);
        addSymPoint(sy, sx);
        addSymPoint(-sy, sx);
        addSymPoint(sy, -sx);
        addSymPoint(-sy, -sx);

        for (const Vec2& p : step.allPoints)
        {
            addUnique(m_outlinePoints, p);
        }

        m_steps.push_back(std::move(step));
    };

    addStep(x, y, d);

    while (x < y)
    {
        if (d < 0)
        {
            d += 2 * x + 3;
        }
        else
        {
            d += 2 * (x - y) + 5;
            y -= 1;
        }

        x += 1;
        addStep(x, y, d);
    }
}

const Vec2& CircleVisualizationSession::center() const
{
    return m_center;
}

int CircleVisualizationSession::radius() const
{
    return m_radius;
}

const std::vector<CircleStep>& CircleVisualizationSession::steps() const
{
    return m_steps;
}

const std::vector<Vec2>& CircleVisualizationSession::outlinePoints() const
{
    return m_outlinePoints;
}

std::vector<Vec2> CircleVisualizationSession::buildGeneratedPoints(std::size_t stepCount) const
{
    std::vector<Vec2> points;
    std::size_t count = std::min(stepCount, m_steps.size());
    for (std::size_t i = 0; i < count; ++i)
    {
        const CircleStep& step = m_steps[i];
        points.insert(points.end(), step.allPoints.begin(), step.allPoints.end());
    }
    return points;
}

std::vector<Vec2> CircleVisualizationSession::buildBasePoints(std::size_t stepCount) const
{
    std::vector<Vec2> points;
    std::size_t count = std::min(stepCount, m_steps.size());
    points.reserve(count);
    for (std::size_t i = 0; i < count; ++i)
    {
        points.push_back(m_steps[i].basePoint);
    }
    return points;
}

std::vector<Vec2> CircleVisualizationSession::buildSymmetryPoints(std::size_t stepCount) const
{
    std::vector<Vec2> points;
    std::size_t count = std::min(stepCount, m_steps.size());
    for (std::size_t i = 0; i < count; ++i)
    {
        const CircleStep& step = m_steps[i];
        points.insert(points.end(), step.symmetryPoints.begin(), step.symmetryPoints.end());
    }
    return points;
}
