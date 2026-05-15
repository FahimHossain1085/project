#include "circle_visualization_system.hpp"

#include <cmath>
#include <iostream>

namespace
{
    int roundToInt(float v)
    {
        return static_cast<int>(std::lround(v));
    }

    std::size_t clampStepCount(std::size_t value, std::size_t max)
    {
        return value > max ? max : value;
    }
}

void CircleVisualizationSystem::setEnabled(bool enabled)
{
    m_enabled = enabled;
}

bool CircleVisualizationSystem::enabled() const
{
    return m_enabled;
}

void CircleVisualizationSystem::update(float /*deltaTime*/, const Scene& scene, AlgorithmPlaybackController& playback)
{
    if (!m_enabled || scene.algorithm() != Scene::Algorithm::Circle)
    {
        m_active = false;
        return;
    }

    Vec2 center = scene.circleCenter();
    int radius = scene.circleRadius();

    const bool centerChanged = (roundToInt(center.x) != roundToInt(m_lastCenter.x)) ||
                               (roundToInt(center.y) != roundToInt(m_lastCenter.y));
    const bool radiusChanged = radius != m_lastRadius;

    if (!m_active || centerChanged || radiusChanged)
    {
        m_lastCenter = center;
        m_lastRadius = radius;
        rebuildSession(scene, playback);
        m_active = true;
    }

    if (!playback.enabled() || playback.renderCount() == 0)
    {
        return;
    }

    std::size_t activeIndex = playback.renderCount() - 1;
    if (activeIndex != m_lastPrintedStep)
    {
        printStepInfo(activeIndex);
        m_lastPrintedStep = activeIndex;
    }
}

CircleRenderData CircleVisualizationSystem::buildRenderData(const Scene& scene,
                                                           const AlgorithmPlaybackController& playback) const
{
    CircleRenderData data;
    if (!m_enabled || !m_active)
    {
        return data;
    }

    const std::vector<CircleStep>& steps = m_session.steps();
    std::size_t stepCount = steps.size();
    if (playback.enabled())
    {
        stepCount = clampStepCount(playback.renderCount(), steps.size());
    }

    data.outline = scene.gridToWorldPoints(m_session.outlinePoints());
    data.basePoints = scene.gridToWorldPoints(m_session.buildBasePoints(stepCount));
    data.symmetryPoints = scene.gridToWorldPoints(m_session.buildSymmetryPoints(stepCount));

    if (playback.enabled() && playback.renderCount() > 0 && stepCount > 0)
    {
        std::size_t activeIndex = stepCount - 1;
        const CircleStep& step = steps[activeIndex];
        data.activeBase.push_back(scene.gridToWorldPoint(step.basePoint));
        data.activeSymmetry = scene.gridToWorldPoints(step.symmetryPoints);
    }

    data.valid = true;
    return data;
}

const CircleVisualizationSession& CircleVisualizationSystem::session() const
{
    return m_session;
}

bool CircleVisualizationSystem::hasSession() const
{
    return m_active && !m_session.steps().empty();
}

void CircleVisualizationSystem::rebuildSession(const Scene& scene, AlgorithmPlaybackController& playback)
{
    m_session.rebuild(scene.circleCenter(), scene.circleRadius());
    playback.reset(m_session.steps().size());
    m_lastPrintedStep = static_cast<std::size_t>(-1);

    printSessionSummary();
    printGeneratedPoints();

    std::cout << "[Playback] SPACE = next point | ENTER = toggle auto-play | R = reset" << std::endl;
}

void CircleVisualizationSystem::printSessionSummary() const
{
    const Vec2& c = m_session.center();
    std::size_t totalPoints = m_session.outlinePoints().size();
    std::size_t totalSteps = m_session.steps().size();

    std::cout << "\n=== Midpoint Circle Session ===\n";
    std::cout << "Center: (" << roundToInt(c.x) << ", " << roundToInt(c.y) << ")\n";
    std::cout << "Radius: " << m_session.radius() << "\n";
    std::cout << "Total steps: " << totalSteps << " | Raster points: " << totalPoints << "\n";
    std::cout << "Decision parameter d starts at 1 - r and updates with integer adds.\n";
    std::cout << "Each step plots the first-octant point then mirrors it using 8-way symmetry.\n";
}

void CircleVisualizationSystem::printGeneratedPoints() const
{
    std::cout << "\nGenerated Circle Points:\n";
    for (const Vec2& p : m_session.outlinePoints())
    {
        std::cout << "(" << roundToInt(p.x) << ", " << roundToInt(p.y) << ")\n";
    }
    std::cout << "\nRaster note: each grid point corresponds to a pixel center on the screen.\n\n";
}

void CircleVisualizationSystem::printStepInfo(std::size_t stepIndex) const
{
    if (stepIndex >= m_session.steps().size())
    {
        return;
    }

    const CircleStep& step = m_session.steps()[stepIndex];
    std::size_t totalPoints = m_session.outlinePoints().size();

    std::cout << "[Circle Step " << (stepIndex + 1) << "/" << m_session.steps().size() << "] "
              << "base=(" << roundToInt(step.basePoint.x) << ", " << roundToInt(step.basePoint.y) << ") "
              << "d=" << step.decision << " | symmetry=" << step.symmetryPoints.size()
              << " | radius=" << m_session.radius() << " | total points=" << totalPoints
              << std::endl;
}
