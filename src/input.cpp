#include "input.hpp"

InputController::InputController()
{
    for (bool& key : m_prevKeys)
    {
        key = false;
    }
}

bool InputController::wasPressed(GLFWwindow* window, int key)
{
    bool current = glfwGetKey(window, key) == GLFW_PRESS;
    bool pressed = current && !m_prevKeys[key];
    m_prevKeys[key] = current;
    return pressed;
}

void InputController::update(GLFWwindow* window, Scene& scene, ShapeManager& shapes)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }

    if (wasPressed(window, GLFW_KEY_1))
    {
        scene.setAlgorithm(Scene::Algorithm::DDA);
    }
    if (wasPressed(window, GLFW_KEY_2))
    {
        scene.setAlgorithm(Scene::Algorithm::Bresenham);
    }
    if (wasPressed(window, GLFW_KEY_3))
    {
        scene.setAlgorithm(Scene::Algorithm::Circle);
    }

    if (wasPressed(window, GLFW_KEY_G))
    {
        scene.toggleGrid();
    }
    if (wasPressed(window, GLFW_KEY_V))
    {
        scene.toggleAxes();
    }
    if (wasPressed(window, GLFW_KEY_R))
    {
        scene.reset();
    }
    if (wasPressed(window, GLFW_KEY_C))
    {
        scene.toggleCompareMode();
    }
    if (wasPressed(window, GLFW_KEY_T))
    {
        m_translationMode = !m_translationMode;
    }
    if (wasPressed(window, GLFW_KEY_P))
    {
        m_rotationMode = !m_rotationMode;
    }
    if (wasPressed(window, GLFW_KEY_B))
    {
        m_scalingMode = !m_scalingMode;
    }

    const int gridStep = 1;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        scene.moveLineStart(0, gridStep);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        scene.moveLineStart(0, -gridStep);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        scene.moveLineStart(-gridStep, 0);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        scene.moveLineStart(gridStep, 0);
    }

    if (scene.algorithm() == Scene::Algorithm::Circle)
    {
        if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
        {
            scene.moveCircleCenter(0, gridStep);
        }
        if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)
        {
            scene.moveCircleCenter(0, -gridStep);
        }
        if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS)
        {
            scene.moveCircleCenter(-gridStep, 0);
        }
        if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS)
        {
            scene.moveCircleCenter(gridStep, 0);
        }
    }
    else
    {
        if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS)
        {
            scene.moveLineEnd(0, gridStep);
        }
        if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS)
        {
            scene.moveLineEnd(0, -gridStep);
        }
        if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS)
        {
            scene.moveLineEnd(-gridStep, 0);
        }
        if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS)
        {
            scene.moveLineEnd(gridStep, 0);
        }
    }

    if (wasPressed(window, GLFW_KEY_LEFT_BRACKET))
    {
        scene.changeCircleRadius(-1);
    }
    if (wasPressed(window, GLFW_KEY_RIGHT_BRACKET))
    {
        scene.changeCircleRadius(1);
    }

    const bool shiftHeld = (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) ||
                           (glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS);

    if (m_scalingMode)
    {
        const float scaleStep = shiftHeld ? 0.1f : 0.02f;
        float sx = 1.0f;
        float sy = 1.0f;

        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        {
            sx -= scaleStep;
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        {
            sx += scaleStep;
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            sy += scaleStep;
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            sy -= scaleStep;
        }

        if (sx != 1.0f || sy != 1.0f)
        {
            shapes.scaleSelected(sx, sy);
        }
    }
    else if (m_rotationMode)
    {
        const float rotateStep = shiftHeld ? 10.0f : 2.0f;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        {
            shapes.rotateSelected(rotateStep);
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        {
            shapes.rotateSelected(-rotateStep);
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            shapes.rotateSelected(rotateStep);
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            shapes.rotateSelected(-rotateStep);
        }
    }
    else if (m_translationMode)
    {
        const float translateStep = shiftHeld ? 3.0f : 1.0f;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        {
            shapes.translateSelected(-translateStep, 0.0f);
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        {
            shapes.translateSelected(translateStep, 0.0f);
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            shapes.translateSelected(0.0f, translateStep);
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            shapes.translateSelected(0.0f, -translateStep);
        }
    }
    else
    {
        const float sceneTranslateStep = 0.02f;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        {
            scene.nudgeTranslation(-sceneTranslateStep, 0.0f);
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        {
            scene.nudgeTranslation(sceneTranslateStep, 0.0f);
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            scene.nudgeTranslation(0.0f, sceneTranslateStep);
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            scene.nudgeTranslation(0.0f, -sceneTranslateStep);
        }
    }

    const float rotateStep = 2.0f;
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    {
        scene.nudgeRotation(-rotateStep);
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
    {
        scene.nudgeRotation(rotateStep);
    }

    const float scaleStep = 0.02f;
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
    {
        scene.nudgeScale(-scaleStep);
    }
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
    {
        scene.nudgeScale(scaleStep);
    }

    const float shearStep = 0.02f;
    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS)
    {
        scene.nudgeShear(-shearStep, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS)
    {
        scene.nudgeShear(shearStep, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS)
    {
        scene.nudgeShear(0.0f, -shearStep);
    }
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS)
    {
        scene.nudgeShear(0.0f, shearStep);
    }

    if (wasPressed(window, GLFW_KEY_Y))
    {
        scene.toggleReflectX();
    }
    if (wasPressed(window, GLFW_KEY_H))
    {
        scene.toggleReflectY();
    }
}
