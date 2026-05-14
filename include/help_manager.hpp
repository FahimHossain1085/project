#pragma once

#include <string>
#include "glfw3.h"
#include "scene.hpp"
#include "mouse_controller.hpp"
#include "input.hpp"

class HelpManager
{
public:
    void printStartup() const;
    void printHelp() const;
    void updateWindowTitle(GLFWwindow* window,
                           const Scene& scene,
                           const MouseController& mouse,
                           const InputController& input);

private:
    const char* algorithmName(Scene::Algorithm algorithm) const;
    const char* toolName(MouseController::Tool tool) const;
    std::string buildWindowTitle(const Scene& scene,
                                 const MouseController& mouse,
                                 const InputController& input) const;

    std::string m_lastTitle;
};
