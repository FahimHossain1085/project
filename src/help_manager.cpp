#include "help_manager.hpp"
#include <iostream>

void HelpManager::printStartup() const
{
    std::cout << "\n=== Interactive 2D Visualizer ===\n";
    std::cout << "Tip: Press F1 anytime to reprint help and controls.\n\n";
    printHelp();
}

void HelpManager::printHelp() const
{
    std::cout << "Controls Overview\n";
    std::cout << "-----------------\n";
    std::cout << "Algorithms\n";
    std::cout << "  1: DDA line | 2: Bresenham line | 3: Midpoint circle\n";
    std::cout << "\n";
    std::cout << "View & Modes\n";
    std::cout << "  G: Toggle grid | V: Toggle axes | C: Toggle compare | Shift+R: Reset scene\n";
    std::cout << "  T: Translate mode | P: Rotate mode | B: Scale mode | 0: Select tool\n";
    std::cout << "\n";
    std::cout << "Mouse Tools\n";
    std::cout << "  4: Point | 5: Line | 6: Circle | 7: Rectangle | 8: Polygon\n";
    std::cout << "\n";
    std::cout << "Edit (Line / Circle)\n";
    std::cout << "  Line start: W/A/S/D | Line end: I/J/K/L\n";
    std::cout << "  Circle center: I/J/K/L | Radius: [ / ]\n";
    std::cout << "\n";
    std::cout << "Transforms\n";
    std::cout << "  Scene: Arrow keys (translate) | Q/E (rotate) | Z/X (scale) | U/O/N/M (shear)\n";
    std::cout << "  Reflect: Y (X-axis) | H (Y-axis)\n";
    std::cout << "  Shape mode active: Arrow keys apply to selected shape (Shift = faster)\n";
    std::cout << "\n";
    std::cout << "Mouse Interaction\n";
    std::cout << "  Left click: create or select | Drag: move selected shape\n";
    std::cout << "  Polygon: left click adds vertices, right click finishes\n";
    std::cout << "\n";
    std::cout << "Algorithm Playback\n";
    std::cout << "  SPACE: next point | ENTER: toggle auto-play | R: reset playback\n";
    std::cout << "\n";
    std::cout << "Console Input\n";
    std::cout << "  Use console prompts to enter x1, y1, x2, y2 and choose algorithm\n";
    std::cout << "\n";
}

void HelpManager::updateWindowTitle(GLFWwindow* window,
                                    const Scene& scene,
                                    const MouseController& mouse,
                                    const InputController& input)
{
    if (!window)
    {
        return;
    }

    std::string title = buildWindowTitle(scene, mouse, input);
    if (title == m_lastTitle)
    {
        return;
    }

    glfwSetWindowTitle(window, title.c_str());
    m_lastTitle = title;
}

const char* HelpManager::algorithmName(Scene::Algorithm algorithm) const
{
    switch (algorithm)
    {
        case Scene::Algorithm::DDA:
            return "DDA";
        case Scene::Algorithm::Bresenham:
            return "Bresenham";
        case Scene::Algorithm::Circle:
            return "Circle";
        default:
            return "Unknown";
    }
}

const char* HelpManager::toolName(MouseController::Tool tool) const
{
    switch (tool)
    {
        case MouseController::Tool::Select:
            return "Select";
        case MouseController::Tool::Point:
            return "Point";
        case MouseController::Tool::Line:
            return "Line";
        case MouseController::Tool::Circle:
            return "Circle";
        case MouseController::Tool::Rectangle:
            return "Rectangle";
        case MouseController::Tool::Polygon:
            return "Polygon";
        default:
            return "Unknown";
    }
}

std::string HelpManager::buildWindowTitle(const Scene& scene,
                                          const MouseController& mouse,
                                          const InputController& input) const
{
    std::string title = "Interactive 2D Visualizer | Algo: ";
    title += algorithmName(scene.algorithm());
    title += " | Tool: ";
    title += toolName(mouse.tool());
    title += " | Edit: ";
    title += input.editModeName();
    title += " | Compare: ";
    title += scene.compareMode() ? "On" : "Off";
    return title;
}
