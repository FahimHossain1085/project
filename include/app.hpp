#pragma once

#include "glad.h"
#include "glfw3.h"
#include "renderer.hpp"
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

    GLFWwindow* m_window = nullptr;
    Renderer m_renderer;
    Scene m_scene;
    InputController m_input;

    static constexpr int kWindowWidth = 900;
    static constexpr int kWindowHeight = 700;
};
