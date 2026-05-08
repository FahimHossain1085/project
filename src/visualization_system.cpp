#include "visualization_system.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

void VisualizationSystem::setEnabled(bool enabled)
{
    m_enabled = enabled;
}

bool VisualizationSystem::enabled() const
{
    return m_enabled;
}

void VisualizationSystem::setPrintInterval(float seconds)
{
    m_interval = seconds > 0.0f ? seconds : 0.1f;
}

void VisualizationSystem::update(float deltaTime, const SceneManager& sceneManager)
{
    if (!m_enabled)
    {
        return;
    }

    m_elapsed += deltaTime;
    if (m_elapsed < m_interval)
    {
        return;
    }
    m_elapsed = 0.0f;

    const Shape* active = sceneManager.activeShape();
    if (!active)
    {
        if (m_lastActiveId != -1)
        {
            std::cout << "[Viz] No shape selected." << std::endl;
            m_lastActiveId = -1;
        }
        return;
    }

    m_lastActiveId = active->id();
    printShapeInfo(*active);
}

void VisualizationSystem::printShapeInfo(const Shape& shape)
{
    std::cout << "[Viz] Shape " << shape.id() << " type " << static_cast<int>(shape.type()) << std::endl;

    std::vector<Vec2> original = shape.controlPoints();
    std::vector<Vec2> transformed;
    transformed.reserve(original.size());
    for (const Vec2& p : original)
    {
        transformed.push_back(shape.transform().apply(p));
    }

    std::cout << "[Viz] Original points:";
    if (original.empty())
    {
        std::cout << " (none)";
    }
    for (const Vec2& p : original)
    {
        std::cout << " (" << p.x << ", " << p.y << ")";
    }
    std::cout << std::endl;

    std::cout << "[Viz] Transformed points:";
    if (transformed.empty())
    {
        std::cout << " (none)";
    }
    for (const Vec2& p : transformed)
    {
        std::cout << " (" << p.x << ", " << p.y << ")";
    }
    std::cout << std::endl;

    std::cout << "[Viz] Transform matrix:\n" << formatMatrix(shape.transform()) << std::endl;
}

std::string VisualizationSystem::formatMatrix(const Mat3& matrix) const
{
    std::ostringstream out;
    out.setf(std::ios::fixed);
    out << std::setprecision(3);

    out << "[" << std::setw(8) << matrix.m[0] << " " << std::setw(8) << matrix.m[3] << " " << std::setw(8) << matrix.m[6] << "]\n";
    out << "[" << std::setw(8) << matrix.m[1] << " " << std::setw(8) << matrix.m[4] << " " << std::setw(8) << matrix.m[7] << "]\n";
    out << "[" << std::setw(8) << matrix.m[2] << " " << std::setw(8) << matrix.m[5] << " " << std::setw(8) << matrix.m[8] << "]";

    return out.str();
}
