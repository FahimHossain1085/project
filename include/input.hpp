#pragma once

#include "glfw3.h"
#include "scene.hpp"
#include "shape_manager.hpp"

class InputController
{
public:
    InputController();

    void update(GLFWwindow* window, Scene& scene, ShapeManager& shapes);

private:
    bool wasPressed(GLFWwindow* window, int key);

    bool m_prevKeys[GLFW_KEY_LAST + 1] = {};
    bool m_translationMode = false;
    bool m_rotationMode = false;
    bool m_scalingMode = false;
};
