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

void InputController::setMode(EditMode mode)
{
    if (m_mode == mode)
    {
        m_mode = EditMode::None;
    }
    else
    {
        m_mode = mode;
    }
}

void InputController::update(GLFWwindow* window,
                             Scene& scene,
                             SceneManager& sceneManager,
                             MouseController& mouse,
                             AlgorithmPlaybackController& playback)
{
    handleGlobal(window);
    handleAlgorithmSwitch(window, scene);
    handleViewToggles(window, scene, mouse, playback);
    handleToolSwitch(window, mouse);
    handleLineEditing(window, scene);
    handleCircleEditing(window, scene);
    handleShapeTransforms(window, sceneManager);
    handleSceneTransforms(window, scene);
    handlePlayback(window, playback);
}

void InputController::handleGlobal(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }

    if (wasPressed(window, GLFW_KEY_F1))
    {
        m_helpRequested = true;
    }
}

bool InputController::consumeHelpRequested()
{
    if (!m_helpRequested)
    {
        return false;
    }

    m_helpRequested = false;
    return true;
}

const char* InputController::editModeName() const
{
    switch (m_mode)
    {
        case EditMode::Translate:
            return "Translate";
        case EditMode::Rotate:
            return "Rotate";
        case EditMode::Scale:
            return "Scale";
        case EditMode::None:
        default:
            return "None";
    }
}

void InputController::handleAlgorithmSwitch(GLFWwindow* window, Scene& scene)
{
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
        if (scene.compareMode())
        {
            scene.toggleCompareMode();
        }
    }
}

void InputController::handleViewToggles(GLFWwindow* window,
                                        Scene& scene,
                                        MouseController& mouse,
                                        AlgorithmPlaybackController& playback)
{
    if (wasPressed(window, GLFW_KEY_G))
    {
        scene.toggleGrid();
    }
    if (wasPressed(window, GLFW_KEY_V))
    {
        scene.toggleAxes();
    }
    const bool shiftHeld = (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) ||
                           (glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS);
    if (wasPressed(window, GLFW_KEY_R))
    {
        if (shiftHeld)
        {
            scene.reset();
        }
        else
        {
            playback.reset(playback.totalPoints());
            playback.setEnabled(true);
        }
    }
    if (wasPressed(window, GLFW_KEY_C))
    {
        scene.toggleCompareMode();
    }

    if (wasPressed(window, GLFW_KEY_T))
    {
        setMode(EditMode::Translate);
    }
    if (wasPressed(window, GLFW_KEY_P))
    {
        setMode(EditMode::Rotate);
    }
    if (wasPressed(window, GLFW_KEY_B))
    {
        setMode(EditMode::Scale);
    }

    if (wasPressed(window, GLFW_KEY_0))
    {
        mouse.setTool(MouseController::Tool::Select);
    }
}

void InputController::handleToolSwitch(GLFWwindow* window, MouseController& mouse)
{
    if (wasPressed(window, GLFW_KEY_4))
    {
        mouse.setTool(MouseController::Tool::Point);
    }
    if (wasPressed(window, GLFW_KEY_5))
    {
        mouse.setTool(MouseController::Tool::Line);
    }
    if (wasPressed(window, GLFW_KEY_6))
    {
        mouse.setTool(MouseController::Tool::Circle);
    }
    if (wasPressed(window, GLFW_KEY_7))
    {
        mouse.setTool(MouseController::Tool::Rectangle);
    }
    if (wasPressed(window, GLFW_KEY_8))
    {
        mouse.setTool(MouseController::Tool::Polygon);
    }
}

void InputController::handleLineEditing(GLFWwindow* window, Scene& scene)
{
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
        return;
    }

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

void InputController::handleCircleEditing(GLFWwindow* window, Scene& scene)
{
    if (scene.algorithm() != Scene::Algorithm::Circle)
    {
        return;
    }

    const int gridStep = 1;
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

    if (wasPressed(window, GLFW_KEY_LEFT_BRACKET))
    {
        scene.changeCircleRadius(-1);
    }
    if (wasPressed(window, GLFW_KEY_RIGHT_BRACKET))
    {
        scene.changeCircleRadius(1);
    }
}

void InputController::handleShapeTransforms(GLFWwindow* window, SceneManager& sceneManager)
{
    const bool shiftHeld = (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) ||
                           (glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS);

    if (m_mode == EditMode::Scale)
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
            sceneManager.scaleSelected(sx, sy);
        }
        return;
    }

    if (m_mode == EditMode::Rotate)
    {
        const float rotateStep = shiftHeld ? 10.0f : 2.0f;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        {
            sceneManager.rotateSelected(rotateStep);
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        {
            sceneManager.rotateSelected(-rotateStep);
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            sceneManager.rotateSelected(rotateStep);
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            sceneManager.rotateSelected(-rotateStep);
        }
        return;
    }

    if (m_mode == EditMode::Translate)
    {
        const float translateStep = shiftHeld ? 3.0f : 1.0f;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        {
            sceneManager.translateSelected(-translateStep, 0.0f);
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        {
            sceneManager.translateSelected(translateStep, 0.0f);
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            sceneManager.translateSelected(0.0f, translateStep);
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            sceneManager.translateSelected(0.0f, -translateStep);
        }
    }
}

void InputController::handleSceneTransforms(GLFWwindow* window, Scene& scene)
{
    if (m_mode != EditMode::None)
    {
        return;
    }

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

void InputController::handlePlayback(GLFWwindow* window, AlgorithmPlaybackController& playback)
{
    if (wasPressed(window, GLFW_KEY_SPACE))
    {
        playback.step();
    }
    if (wasPressed(window, GLFW_KEY_ENTER) || wasPressed(window, GLFW_KEY_KP_ENTER))
    {
        playback.toggleAutoPlay();
    }
}
