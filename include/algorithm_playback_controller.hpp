#pragma once

#include <cstddef>

class AlgorithmPlaybackController
{
public:
    void setEnabled(bool enabled);
    bool enabled() const;

    void setAutoPlayRate(float pointsPerSecond);
    float autoPlayRate() const;

    void reset(std::size_t totalPoints);
    void step();
    void toggleAutoPlay();
    bool autoPlay() const;

    void update(float deltaTime);

    std::size_t renderCount() const;
    std::size_t totalPoints() const;

private:
    bool m_enabled = false;
    bool m_autoPlay = false;
    float m_rate = 12.0f;
    float m_accumulator = 0.0f;
    std::size_t m_totalPoints = 0;
    std::size_t m_renderCount = 0;
};
