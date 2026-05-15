#pragma once

#include "glad.h"
#include "glfw3.h"
#include "grid_renderer.hpp"
#include "point_renderer.hpp"
#include "scene_manager.hpp"
#include "mouse_controller.hpp"
#include "animation_system.hpp"
#include "comparison_system.hpp"
#include "label_renderer.hpp"
#include "visualization_system.hpp"
#include "algorithm_visualizer.hpp"
#include "coordinate_input_manager.hpp"
#include "algorithm_playback_controller.hpp"
#include "circle_visualization_system.hpp"
#include "render_system.hpp"
#include "theme.hpp"
#include <vector>
#include "scene.hpp"
#include "input.hpp"
#include "help_manager.hpp"

class App
{
public:
    bool init();
    void run();
    void shutdown();

private:
    static void framebufferSizeCallback(GLFWwindow* window, int width, int height);
    static void cursorPosCallback(GLFWwindow* window, double xpos, double ypos);
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    void handleResize(int width, int height);

    GLFWwindow* m_window = nullptr;
    GridRenderer m_grid;
    PointRenderer m_points;
    SceneManager m_sceneManager;
    Scene m_scene;
    InputController m_input;
    MouseController m_mouse;
    AnimationSystem m_animation;
    AlgorithmComparisonSystem m_comparison;
    VisualizationSystem m_visualizer;
    AlgorithmVisualizer m_algorithmVisualizer;
    CoordinateInputManager m_consoleInput;
    AlgorithmPlaybackController m_playback;
    CircleVisualizationSystem m_circleViz;
    LabelRenderer m_labels;
    RenderSystem m_renderer;
    Theme m_theme;
    HelpManager m_help;
    std::vector<Vec2> m_labelPoints;

    static constexpr int kWindowWidth = 900;
    static constexpr int kWindowHeight = 700;
};
