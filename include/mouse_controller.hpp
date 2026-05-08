#pragma once

#include <vector>
#include "glfw3.h"
#include "math2d.hpp"
#include "scene.hpp"
#include "shape_manager.hpp"

class MouseController
{
public:
    enum class Tool
    {
        Select,
        Point,
        Line,
        Circle,
        Rectangle,
        Polygon
    };

    void attach(Scene* scene, ShapeManager* shapes);
    void setViewport(int width, int height);
    void setGridHalfSize(int halfSize);

    void setTool(Tool tool);
    Tool tool() const;

    void onCursorPos(GLFWwindow* window, double xpos, double ypos);
    void onMouseButton(GLFWwindow* window, int button, int action, int mods);

    bool hasPreview() const;
    std::vector<Vec2> previewWorldPoints() const;

private:
    Vec2 screenToWorld(GLFWwindow* window, double xpos, double ypos) const;
    Vec2 worldToGrid(const Vec2& world) const;
    Vec2 gridToWorld(const Vec2& grid) const;
    void updatePreview(const Vec2& currentGrid);
    void clearPreview();

    Scene* m_scene = nullptr;
    ShapeManager* m_shapes = nullptr;

    Tool m_tool = Tool::Select;
    bool m_drawing = false;
    bool m_dragging = false;

    int m_gridHalfSize = 50;
    Vec2 m_aspect{1.0f, 1.0f};

    Vec2 m_anchorGrid{0.0f, 0.0f};
    Vec2 m_lastDragGrid{0.0f, 0.0f};
    std::vector<Vec2> m_polygonVertices;
    std::vector<Vec2> m_previewGridPoints;
};
