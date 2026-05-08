#pragma once

#include "glad.h"
#include "glfw3.h"
#include "grid_renderer.hpp"
#include "point_renderer.hpp"
#include "shape_manager.hpp"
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
    void handleResize(int width, int height);

    GLFWwindow* m_window = nullptr;
    GridRenderer m_grid;
    PointRenderer m_points;
    ShapeManager m_shapeManager;
    Scene m_scene;
    InputController m_input;

    static constexpr int kWindowWidth = 900;
    static constexpr int kWindowHeight = 700;
};
