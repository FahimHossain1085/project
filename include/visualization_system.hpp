#pragma once

#include <string>
#include "scene_manager.hpp"

class VisualizationSystem
{
public:
    void setEnabled(bool enabled);
    bool enabled() const;

    void setPrintInterval(float seconds);
    void update(float deltaTime, const SceneManager& sceneManager);

private:
    void printShapeInfo(const Shape& shape);
    std::string formatMatrix(const Mat3& matrix) const;

    bool m_enabled = true;
    float m_interval = 0.5f;
    float m_elapsed = 0.0f;
    int m_lastActiveId = -1;
};
