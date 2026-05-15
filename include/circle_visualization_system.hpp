#pragma once

#include <cstddef>
#include <vector>
#include "algorithm_playback_controller.hpp"
#include "circle_visualization_session.hpp"
#include "scene.hpp"

struct CircleRenderData
{
    std::vector<Vec2> outline;
    std::vector<Vec2> basePoints;
    std::vector<Vec2> symmetryPoints;
    std::vector<Vec2> activeBase;
    std::vector<Vec2> activeSymmetry;
    bool valid = false;
};

class CircleVisualizationSystem
{
public:
    void setEnabled(bool enabled);
    bool enabled() const;

    void update(float deltaTime, const Scene& scene, AlgorithmPlaybackController& playback);
    CircleRenderData buildRenderData(const Scene& scene, const AlgorithmPlaybackController& playback) const;

    const CircleVisualizationSession& session() const;
    bool hasSession() const;

private:
    void rebuildSession(const Scene& scene, AlgorithmPlaybackController& playback);
    void printSessionSummary() const;
    void printGeneratedPoints() const;
    void printStepInfo(std::size_t stepIndex) const;

    bool m_enabled = true;
    bool m_active = false;
    Vec2 m_lastCenter{0.0f, 0.0f};
    int m_lastRadius = -1;
    std::size_t m_lastPrintedStep = static_cast<std::size_t>(-1);
    CircleVisualizationSession m_session;
};
