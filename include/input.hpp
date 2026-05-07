#pragma once

#include "glfw3.h"
#include "scene.hpp"

class InputController
{
public:
    InputController();

    void update(GLFWwindow* window, Scene& scene);

private:
    bool wasPressed(GLFWwindow* window, int key);

    bool m_prevKeys[GLFW_KEY_LAST + 1] = {};
};
