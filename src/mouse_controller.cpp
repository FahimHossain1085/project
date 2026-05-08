#include "mouse_controller.hpp"
#include "point_shape.hpp"
#include "line_shape.hpp"
#include "circle_shape.hpp"
#include "polygon_shape.hpp"
#include <cmath>

void MouseController::attach(Scene* scene, ShapeManager* shapes)
{
    m_scene = scene;
    m_shapes = shapes;
}

void MouseController::setViewport(int width, int height)
{
    if (width <= 0 || height <= 0)
    {
        m_aspect = Vec2{1.0f, 1.0f};
        return;
    }

    float w = static_cast<float>(width);
    float h = static_cast<float>(height);
    if (w >= h)
    {
        m_aspect = Vec2{h / w, 1.0f};
    }
    else
    {
        m_aspect = Vec2{1.0f, w / h};
    }
}

void MouseController::setGridHalfSize(int halfSize)
{
    m_gridHalfSize = halfSize > 0 ? halfSize : 1;
}

void MouseController::setTool(Tool tool)
{
    m_tool = tool;
    m_drawing = false;
    m_dragging = false;
    m_polygonVertices.clear();
    clearPreview();
}

MouseController::Tool MouseController::tool() const
{
    return m_tool;
}

void MouseController::onCursorPos(GLFWwindow* window, double xpos, double ypos)
{
    Vec2 world = screenToWorld(window, xpos, ypos);
    Vec2 grid = worldToGrid(world);

    if (m_dragging && m_shapes)
    {
        Vec2 delta{grid.x - m_lastDragGrid.x, grid.y - m_lastDragGrid.y};
        if (delta.x != 0.0f || delta.y != 0.0f)
        {
            m_shapes->translateSelected(delta.x, delta.y);
            m_lastDragGrid = grid;
        }
        return;
    }

    if (m_drawing)
    {
        updatePreview(grid);
    }
}

void MouseController::onMouseButton(GLFWwindow* window, int button, int action, int mods)
{
    if (!m_scene || !m_shapes)
    {
        return;
    }

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double xpos = 0.0;
        double ypos = 0.0;
        glfwGetCursorPos(window, &xpos, &ypos);
        Vec2 grid = worldToGrid(screenToWorld(window, xpos, ypos));

        if (m_tool == Tool::Select)
        {
            bool selected = m_shapes->selectNearest(grid, 2.0f);
            if (selected)
            {
                m_dragging = true;
                m_lastDragGrid = grid;
            }
            return;
        }

        if (m_tool == Tool::Point)
        {
            auto point = std::make_unique<PointShape>(grid);
            m_shapes->addShape(std::move(point));
            return;
        }

        if (!m_drawing)
        {
            m_anchorGrid = grid;
            m_drawing = true;
            if (m_tool == Tool::Polygon)
            {
                m_polygonVertices.clear();
                m_polygonVertices.push_back(grid);
            }
            updatePreview(grid);
            return;
        }

        if (m_tool == Tool::Line)
        {
            LineAlgorithm algo = LineAlgorithm::DDA;
            if (m_scene->algorithm() == Scene::Algorithm::Bresenham)
            {
                algo = LineAlgorithm::Bresenham;
            }

            auto line = std::make_unique<LineShape>(m_anchorGrid, grid, algo);
            m_shapes->addShape(std::move(line));
            m_drawing = false;
            clearPreview();
        }
        else if (m_tool == Tool::Circle)
        {
            float dx = grid.x - m_anchorGrid.x;
            float dy = grid.y - m_anchorGrid.y;
            int radius = static_cast<int>(std::round(std::sqrt(dx * dx + dy * dy)));
            auto circle = std::make_unique<CircleShape>(m_anchorGrid, radius);
            m_shapes->addShape(std::move(circle));
            m_drawing = false;
            clearPreview();
        }
        else if (m_tool == Tool::Rectangle)
        {
            auto rect = std::make_unique<RectangleShape>(m_anchorGrid, grid, LineAlgorithm::Bresenham);
            m_shapes->addShape(std::move(rect));
            m_drawing = false;
            clearPreview();
        }
        else if (m_tool == Tool::Polygon)
        {
            m_polygonVertices.push_back(grid);
            updatePreview(grid);
        }
    }

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
    {
        m_dragging = false;
    }

    if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS)
    {
        if (m_tool == Tool::Polygon && m_polygonVertices.size() >= 3)
        {
            auto poly = std::make_unique<PolygonShape>(m_polygonVertices, LineAlgorithm::Bresenham);
            m_shapes->addShape(std::move(poly));
        }
        m_drawing = false;
        m_dragging = false;
        m_polygonVertices.clear();
        clearPreview();
    }
}

bool MouseController::hasPreview() const
{
    return !m_previewGridPoints.empty();
}

std::vector<Vec2> MouseController::previewWorldPoints() const
{
    std::vector<Vec2> worldPoints;
    worldPoints.reserve(m_previewGridPoints.size());
    for (const Vec2& p : m_previewGridPoints)
    {
        worldPoints.push_back(gridToWorld(p));
    }
    return worldPoints;
}

Vec2 MouseController::screenToWorld(GLFWwindow* window, double xpos, double ypos) const
{
    int width = 1;
    int height = 1;
    glfwGetFramebufferSize(window, &width, &height);

    float ndcX = static_cast<float>((xpos / width) * 2.0 - 1.0);
    float ndcY = static_cast<float>(1.0 - (ypos / height) * 2.0);

    float worldX = ndcX / m_aspect.x;
    float worldY = ndcY / m_aspect.y;
    return Vec2{worldX, worldY};
}

Vec2 MouseController::worldToGrid(const Vec2& world) const
{
    float scale = static_cast<float>(m_gridHalfSize);
    return Vec2{world.x * scale, world.y * scale};
}

Vec2 MouseController::gridToWorld(const Vec2& grid) const
{
    float scale = 1.0f / static_cast<float>(m_gridHalfSize);
    return Vec2{grid.x * scale, grid.y * scale};
}

void MouseController::updatePreview(const Vec2& currentGrid)
{
    m_previewGridPoints.clear();

    if (m_tool == Tool::Line)
    {
        LineAlgorithm algo = LineAlgorithm::DDA;
        if (m_scene && m_scene->algorithm() == Scene::Algorithm::Bresenham)
        {
            algo = LineAlgorithm::Bresenham;
        }

        if (algo == LineAlgorithm::DDA)
        {
            m_previewGridPoints = DdaLine::generate(m_anchorGrid, currentGrid);
        }
        else
        {
            m_previewGridPoints = BresenhamLine::generate(m_anchorGrid, currentGrid);
        }
        return;
    }

    if (m_tool == Tool::Circle)
    {
        float dx = currentGrid.x - m_anchorGrid.x;
        float dy = currentGrid.y - m_anchorGrid.y;
        int radius = static_cast<int>(std::round(std::sqrt(dx * dx + dy * dy)));
        m_previewGridPoints = MidpointCircle::generate(m_anchorGrid, radius);
        return;
    }

    if (m_tool == Tool::Rectangle)
    {
        RectangleShape rect(m_anchorGrid, currentGrid, LineAlgorithm::Bresenham);
        m_previewGridPoints = rect.buildPoints();
        return;
    }

    if (m_tool == Tool::Polygon)
    {
        std::vector<Vec2> vertices = m_polygonVertices;
        vertices.push_back(currentGrid);
        PolygonShape poly(vertices, LineAlgorithm::Bresenham);
        m_previewGridPoints = poly.buildPoints();
    }
}

void MouseController::clearPreview()
{
    m_previewGridPoints.clear();
}
