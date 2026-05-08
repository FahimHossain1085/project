#include "animation_system.hpp"
#include <cmath>

void AnimationSystem::setEnabled(bool enabled)
{
    m_enabled = enabled;
}

bool AnimationSystem::enabled() const
{
    return m_enabled;
}

void AnimationSystem::setRotationSpeed(float degreesPerSecond)
{
    m_rotationSpeed = degreesPerSecond;
}

void AnimationSystem::setScaleSpeed(float cyclesPerSecond)
{
    m_scaleSpeed = cyclesPerSecond;
}

void AnimationSystem::setScaleAmplitude(float amplitude)
{
    m_scaleAmplitude = amplitude;
}

void AnimationSystem::update(float deltaTime, SceneManager& sceneManager)
{
    if (!m_enabled)
    {
        return;
    }

    if (deltaTime <= 0.0f)
    {
        return;
    }

    if (m_rotationSpeed != 0.0f)
    {
        sceneManager.rotateSelected(m_rotationSpeed * deltaTime);
    }

    if (m_scaleAmplitude > 0.0f && m_scaleSpeed > 0.0f)
    {
        m_scalePhase += deltaTime * m_scaleSpeed * 6.28318530718f;
        float targetScale = 1.0f + m_scaleAmplitude * std::sin(m_scalePhase);
        float ratio = targetScale / m_lastScale;
        sceneManager.scaleSelected(ratio, ratio);
        m_lastScale = targetScale;
    }
}
