#pragma once

#include "glfw3.h"
#include "scene.hpp"
#include "scene_manager.hpp"
#include "mouse_controller.hpp"
#include "algorithm_playback_controller.hpp"

class InputController
{
public:
    InputController();

    void update(GLFWwindow* window,
                Scene& scene,
                SceneManager& sceneManager,
                MouseController& mouse,
                AlgorithmPlaybackController& playback);
    bool consumeHelpRequested();
    const char* editModeName() const;

private:
    enum class EditMode
    {
        None,
        Translate,
        Rotate,
        Scale
    };

    bool wasPressed(GLFWwindow* window, int key);
    void setMode(EditMode mode);

    void handleGlobal(GLFWwindow* window);
    void handleAlgorithmSwitch(GLFWwindow* window, Scene& scene);
    void handleViewToggles(GLFWwindow* window,
                           Scene& scene,
                           MouseController& mouse,
                           AlgorithmPlaybackController& playback);
    void handleToolSwitch(GLFWwindow* window, MouseController& mouse);
    void handleLineEditing(GLFWwindow* window, Scene& scene);
    void handleCircleEditing(GLFWwindow* window, Scene& scene);
    void handleShapeTransforms(GLFWwindow* window, SceneManager& sceneManager);
    void handleSceneTransforms(GLFWwindow* window, Scene& scene);
    void handlePlayback(GLFWwindow* window, AlgorithmPlaybackController& playback);

    bool m_prevKeys[GLFW_KEY_LAST + 1] = {};
    EditMode m_mode = EditMode::None;
    bool m_helpRequested = false;
};
