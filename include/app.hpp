#pragma once

#include "glad.h"
#include "glfw3.h"
#include "grid_renderer.hpp"
#include "point_renderer.hpp"
#include "shape_manager.hpp"
#include "mouse_controller.hpp"
#include "scene.hpp"
#include "input.hpp"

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
    ShapeManager m_shapeManager;
    Scene m_scene;
    InputController m_input;
    MouseController m_mouse;

    static constexpr int kWindowWidth = 900;
    static constexpr int kWindowHeight = 700;
};
