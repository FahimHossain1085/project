#include "algorithm_playback_controller.hpp"

#include <algorithm>

void AlgorithmPlaybackController::setEnabled(bool enabled)
{
    m_enabled = enabled;
}

bool AlgorithmPlaybackController::enabled() const
{
    return m_enabled;
}

void AlgorithmPlaybackController::setAutoPlayRate(float pointsPerSecond)
{
    m_rate = pointsPerSecond > 0.0f ? pointsPerSecond : 1.0f;
}

float AlgorithmPlaybackController::autoPlayRate() const
{
    return m_rate;
}

void AlgorithmPlaybackController::reset(std::size_t totalPoints)
{
    m_totalPoints = totalPoints;
    m_renderCount = 0;
    m_accumulator = 0.0f;
    m_enabled = false;
    m_autoPlay = false;
}

void AlgorithmPlaybackController::step()
{
    if (m_totalPoints == 0)
    {
        return;
    }

    m_enabled = true;
    m_autoPlay = false;
    m_renderCount = std::min(m_totalPoints, m_renderCount + 1);
}

void AlgorithmPlaybackController::toggleAutoPlay()
{
    if (m_totalPoints == 0)
    {
        return;
    }

    m_enabled = true;
    m_autoPlay = !m_autoPlay;
    if (m_autoPlay && m_renderCount == 0)
    {
        m_renderCount = 1;
    }
}

bool AlgorithmPlaybackController::autoPlay() const
{
    return m_autoPlay;
}

void AlgorithmPlaybackController::update(float deltaTime)
{
    if (!m_enabled || !m_autoPlay || m_totalPoints == 0)
    {
        return;
    }

    m_accumulator += deltaTime * m_rate;
    std::size_t stepCount = static_cast<std::size_t>(m_accumulator);
    if (stepCount == 0)
    {
        return;
    }

    m_accumulator -= static_cast<float>(stepCount);
    m_renderCount = std::min(m_totalPoints, m_renderCount + stepCount);

    if (m_renderCount >= m_totalPoints)
    {
        m_autoPlay = false;
    }
}

std::size_t AlgorithmPlaybackController::renderCount() const
{
    return m_renderCount;
}

std::size_t AlgorithmPlaybackController::totalPoints() const
{
    return m_totalPoints;
}
