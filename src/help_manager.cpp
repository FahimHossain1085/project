// help_manager.cpp  –  Drop-in replacement for the circle branch
// Beginner-friendly terminal UI: coloured banners, clear sections, contextual tips.
//
// HOW TO USE
//   Copy this file over project/src/help_manager.cpp and rebuild.
//   No header changes are needed – the public API is identical.
//
// ANSI colour support
//   Works on Linux / macOS terminals out of the box.
//   On Windows, enable virtual-terminal processing once in main() before App::init():
//       #ifdef _WIN32
//       #include <windows.h>
//       HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
//       DWORD mode = 0;
//       GetConsoleMode(h, &mode);
//       SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
//       #endif

#include "help_manager.hpp"
#include <iostream>
#include <string>

// ---------------------------------------------------------------------------
// ANSI escape helpers
// ---------------------------------------------------------------------------
namespace ansi
{
    static const char* RESET  = "\033[0m";
    static const char* BOLD   = "\033[1m";
    static const char* DIM    = "\033[2m";

    // Foreground colours
    static const char* BLACK  = "\033[30m";
    static const char* RED    = "\033[31m";
    static const char* GREEN  = "\033[32m";
    static const char* YELLOW = "\033[33m";
    static const char* BLUE   = "\033[34m";
    static const char* MAGENTA= "\033[35m";
    static const char* CYAN   = "\033[36m";
    static const char* WHITE  = "\033[37m";

    // Background colours
    static const char* BG_BLUE   = "\033[44m";
    static const char* BG_CYAN   = "\033[46m";
    static const char* BG_BLACK  = "\033[40m";
}

// ---------------------------------------------------------------------------
// Small layout helpers
// ---------------------------------------------------------------------------
namespace
{
    // Print a full-width horizontal rule
    void rule(const char* colour = ansi::DIM)
    {
        std::cout << colour
                  << "──────────────────────────────────────────────────────────\n"
                  << ansi::RESET;
    }

    // Print a section header like  ► ALGORITHMS
    void section(const char* icon, const char* title, const char* colour = ansi::CYAN)
    {
        std::cout << "\n" << colour << ansi::BOLD
                  << icon << " " << title
                  << ansi::RESET << "\n";
    }

    // Print a single keybind row:  [KEY]  description
    void key(const char* keys, const char* desc, const char* keyColour = ansi::YELLOW)
    {
        std::cout << "  " << keyColour << ansi::BOLD
                  << keys
                  << ansi::RESET << "  " << desc << "\n";
    }

    // Print a tip line
    void tip(const char* text)
    {
        std::cout << ansi::GREEN << "  💡 TIP  " << ansi::RESET << text << "\n";
    }
}

// ---------------------------------------------------------------------------
// HelpManager public methods
// ---------------------------------------------------------------------------

void HelpManager::printStartup() const
{
    // ── Big welcome banner ──────────────────────────────────────────────────
    std::cout << "\n";
    std::cout << ansi::BG_BLUE << ansi::WHITE << ansi::BOLD;
    std::cout << "  ╔══════════════════════════════════════════════════════╗  \n";
    std::cout << "  ║        Interactive 2D Algorithm Visualizer           ║  \n";
    std::cout << "  ║     Midpoint Circle  ·  DDA  ·  Bresenham Line       ║  \n";
    std::cout << "  ╚══════════════════════════════════════════════════════╝  \n";
    std::cout << ansi::RESET << "\n";

    // ── Quick-start guide ───────────────────────────────────────────────────
    std::cout << ansi::BOLD << "  QUICK START  (3 steps to draw your first circle)\n" << ansi::RESET;
    rule(ansi::DIM);
    std::cout << "  " << ansi::CYAN << "Step 1" << ansi::RESET
              << "  Press " << ansi::YELLOW << ansi::BOLD << "[3]" << ansi::RESET
              << " to select the Midpoint Circle algorithm.\n";
    std::cout << "  " << ansi::CYAN << "Step 2" << ansi::RESET
              << "  Use " << ansi::YELLOW << ansi::BOLD << "[I/J/K/L]" << ansi::RESET
              << " to move the circle centre, "
              << ansi::YELLOW << ansi::BOLD << "[ ] / [ ]" << ansi::RESET
              << " to resize.\n";
    std::cout << "  " << ansi::CYAN << "Step 3" << ansi::RESET
              << "  Press " << ansi::YELLOW << ansi::BOLD << "[ENTER]" << ansi::RESET
              << " to auto-play step-by-step, or "
              << ansi::YELLOW << ansi::BOLD << "[SPACE]" << ansi::RESET
              << " to advance one point at a time.\n";
    rule(ansi::DIM);

    std::cout << "\n  " << ansi::DIM
              << "Full controls are printed below. Press "
              << ansi::RESET << ansi::YELLOW << ansi::BOLD << "[F1]" << ansi::RESET
              << ansi::DIM << " at any time to reprint them.\n" << ansi::RESET << "\n";

    printHelp();
}

void HelpManager::printHelp() const
{
    rule();
    std::cout << ansi::BG_BLACK << ansi::WHITE << ansi::BOLD
              << "  CONTROLS REFERENCE                                        \n"
              << ansi::RESET;
    rule();

    // ── Algorithms ──────────────────────────────────────────────────────────
    section("◆", "ALGORITHMS  (switch at any time)");
    key("[1]",            "DDA line drawing");
    key("[2]",            "Bresenham line drawing");
    key("[3]",            "Midpoint circle drawing  ← you are here (circle branch)");
    tip("When you switch algorithms the canvas updates instantly.");

    // ── Circle-specific editing ─────────────────────────────────────────────
    section("○", "CIRCLE EDITING  (active when algorithm = Circle)", ansi::MAGENTA);
    key("[I] [K]",        "Move circle centre  UP / DOWN");
    key("[J] [L]",        "Move circle centre  LEFT / RIGHT");
    key("[[]  []]",       "Decrease / Increase radius by 1 unit");
    tip("The step-by-step log below the canvas shows the decision variable d for each pixel.");

    // ── Line editing ─────────────────────────────────────────────────────────
    section("─", "LINE EDITING  (active when algorithm = DDA or Bresenham)", ansi::BLUE);
    key("[W][A][S][D]",   "Move line  START point");
    key("[I][J][K][L]",   "Move line  END point");
    tip("You can also type coordinates directly in the console (see CONSOLE INPUT below).");

    // ── Algorithm playback ───────────────────────────────────────────────────
    section("▶", "STEP-BY-STEP PLAYBACK");
    key("[SPACE]",        "Draw  next  pixel (advance one step)");
    key("[ENTER]",        "Toggle  auto-play  (plays through all steps automatically)");
    key("[R]",            "Reset playback back to step 0");
    tip("Each step prints pixel coordinates and the decision variable to this console.");

    // ── Mouse tools ──────────────────────────────────────────────────────────
    section("🖱", "MOUSE TOOLS  (click in the OpenGL window)");
    key("[0]",            "Select tool  – click a shape to select it");
    key("[4]",            "Point tool   – click to place a point");
    key("[5]",            "Line tool    – click-drag to draw a line");
    key("[6]",            "Circle tool  – click-drag to draw a circle");
    key("[7]",            "Rectangle    – click-drag to draw a rectangle");
    key("[8]",            "Polygon      – left-click adds vertices, right-click finishes");
    tip("Selected shapes can be moved by dragging them.");

    // ── Transform modes ──────────────────────────────────────────────────────
    section("⟳", "SHAPE TRANSFORMS  (first select a shape with [0])");
    key("[T]  + Arrow",   "Translate (move) selected shape  |  hold SHIFT = 3× faster");
    key("[P]  + Arrow",   "Rotate  selected shape           |  hold SHIFT = 10°/step");
    key("[B]  + Arrow",   "Scale   selected shape           |  hold SHIFT = 5× faster");
    tip("Press the same key again ([T] / [P] / [B]) to exit that transform mode.");

    // ── Scene-level transforms ───────────────────────────────────────────────
    section("⊕", "SCENE TRANSFORMS  (no shape selected)", ansi::BLUE);
    key("Arrow keys",     "Pan / translate the whole scene");
    key("[Q] / [E]",      "Rotate the scene counter-clockwise / clockwise");
    key("[Z] / [X]",      "Zoom out / in (scale scene)");
    key("[U] / [O]",      "Horizontal shear  ←  /  →");
    key("[N] / [M]",      "Vertical shear    ↓  /  ↑");
    key("[Y]",            "Reflect scene across the X-axis");
    key("[H]",            "Reflect scene across the Y-axis");
    key("[Shift+R]",      "Reset scene to default (clears all transforms)");

    // ── View toggles ─────────────────────────────────────────────────────────
    section("👁", "VIEW TOGGLES");
    key("[G]",            "Toggle grid  on / off");
    key("[V]",            "Toggle axis lines  on / off");
    key("[C]",            "Toggle compare mode  (overlay DDA & Bresenham simultaneously)");
    tip("Compare mode is disabled automatically when switching to Circle algorithm.");

    // ── Console input ─────────────────────────────────────────────────────────
    section("⌨", "CONSOLE INPUT  (type in this terminal window)", ansi::GREEN);
    std::cout << "  The console runs alongside the visualizer.\n";
    std::cout << "  When prompted, enter coordinates to draw a line:\n\n";
    std::cout << "    " << ansi::DIM << "Enter x1: " << ansi::RESET
              << ansi::GREEN << "5" << ansi::RESET << "\n";
    std::cout << "    " << ansi::DIM << "Enter y1: " << ansi::RESET
              << ansi::GREEN << "3" << ansi::RESET << "\n";
    std::cout << "    " << ansi::DIM << "Enter x2: " << ansi::RESET
              << ansi::GREEN << "12" << ansi::RESET << "\n";
    std::cout << "    " << ansi::DIM << "Enter y2: " << ansi::RESET
              << ansi::GREEN << "8" << ansi::RESET << "\n";
    std::cout << "    " << ansi::DIM << "Choose algorithm (1=DDA, 2=Bresenham, 3=Compare): "
              << ansi::RESET << ansi::GREEN << "1" << ansi::RESET << "\n\n";
    key("[q]",            "Type 'q' at any prompt to stop console input");
    tip("Coordinates live on the grid that fills the window; valid range is roughly -50 to +50.");

    // ── Misc ──────────────────────────────────────────────────────────────────
    section("✦", "MISCELLANEOUS");
    key("[F1]",           "Reprint this help screen");
    key("[ESC]",          "Quit the application");

    rule();
    std::cout << ansi::DIM
              << "  Window title bar always shows the current algorithm, tool, and edit mode.\n"
              << ansi::RESET << "\n";
}

// ---------------------------------------------------------------------------
// Window title bar – unchanged logic, same API
// ---------------------------------------------------------------------------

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
        case Scene::Algorithm::DDA:       return "DDA";
        case Scene::Algorithm::Bresenham: return "Bresenham";
        case Scene::Algorithm::Circle:    return "Midpoint Circle";
        default:                          return "Unknown";
    }
}

const char* HelpManager::toolName(MouseController::Tool tool) const
{
    switch (tool)
    {
        case MouseController::Tool::Select:    return "Select";
        case MouseController::Tool::Point:     return "Point";
        case MouseController::Tool::Line:      return "Line";
        case MouseController::Tool::Circle:    return "Circle";
        case MouseController::Tool::Rectangle: return "Rectangle";
        case MouseController::Tool::Polygon:   return "Polygon";
        default:                               return "Unknown";
    }
}

std::string HelpManager::buildWindowTitle(const Scene& scene,
                                          const MouseController& mouse,
                                          const InputController& input) const
{
    std::string title = "2D Visualizer  |  Algo: ";
    title += algorithmName(scene.algorithm());
    title += "  |  Tool: ";
    title += toolName(mouse.tool());
    title += "  |  Edit: ";
    title += input.editModeName();
    title += "  |  Compare: ";
    title += scene.compareMode() ? "ON" : "off";
    return title;
}