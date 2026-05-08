#pragma once

#include "scene_manager.hpp"

class AnimationSystem
{
public:
    void setEnabled(bool enabled);
    bool enabled() const;

    void setRotationSpeed(float degreesPerSecond);
    void setScaleSpeed(float cyclesPerSecond);
    void setScaleAmplitude(float amplitude);

    void update(float deltaTime, SceneManager& sceneManager);

private:
    bool m_enabled = false;
    float m_rotationSpeed = 30.0f;
    float m_scaleSpeed = 1.0f;
    float m_scaleAmplitude = 0.2f;

    float m_scalePhase = 0.0f;
    float m_lastScale = 1.0f;
};
