#pragma once

#include <vector>
#include "grid_renderer.hpp"
#include "point_renderer.hpp"
#include "label_renderer.hpp"
#include "comparison_system.hpp"
#include "algorithm_playback_controller.hpp"
#include "circle_visualization_system.hpp"
#include "scene.hpp"
#include "scene_manager.hpp"
#include "mouse_controller.hpp"
#include "theme.hpp"

class RenderSystem
{
public:
    void setTheme(const Theme& theme);
    const Theme& theme() const;

    void setLabelPoints(std::vector<Vec2> points);
    void render(GridRenderer& grid,
                PointRenderer& points,
                const Scene& scene,
                const SceneManager& sceneManager,
                const MouseController& mouse,
                const AlgorithmComparisonSystem& comparison,
                const AlgorithmPlaybackController& playback,
                const CircleVisualizationSystem& circleViz,
                const Mat3& view,
                const Mat3& mvp);

private:
    Theme m_theme;
    std::vector<Vec2> m_labelPoints;
    std::vector<Vec2> m_originalWorld;
    std::vector<Vec2> m_transformedWorld;
};
