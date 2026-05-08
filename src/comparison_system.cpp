#include "comparison_system.hpp"

#include <iostream>

void AlgorithmComparisonSystem::setEnabled(bool enabled)
{
    m_enabled = enabled;
}

bool AlgorithmComparisonSystem::enabled() const
{
    return m_enabled;
}

void AlgorithmComparisonSystem::setPrintInterval(float seconds)
{
    m_interval = seconds > 0.0f ? seconds : 0.1f;
}

void AlgorithmComparisonSystem::update(float deltaTime, const Scene& scene, bool compareMode)
{
    if (!m_enabled || !compareMode)
    {
        m_batches.clear();
        return;
    }

    rebuildBatches(scene);

    m_elapsed += deltaTime;
    if (m_elapsed >= m_interval)
    {
        m_elapsed = 0.0f;
        printStats(scene);
    }
}

const std::vector<ComparisonBatch>& AlgorithmComparisonSystem::batches() const
{
    return m_batches;
}

void AlgorithmComparisonSystem::rebuildBatches(const Scene& scene)
{
    m_batches.clear();

    ComparisonBatch dda;
    dda.points = scene.buildDdaPoints();
    dda.color = Vec4{0.2f, 0.8f, 1.0f, 1.0f};
    dda.pointSize = 6.0f;
    dda.label = "DDA";

    ComparisonBatch bres;
    bres.points = scene.buildBresenhamPoints();
    bres.color = Vec4{1.0f, 0.4f, 0.4f, 1.0f};
    bres.pointSize = 6.0f;
    bres.label = "Bresenham";

    m_batches.push_back(std::move(dda));
    m_batches.push_back(std::move(bres));
}

void AlgorithmComparisonSystem::printStats(const Scene& scene)
{
    std::vector<Vec2> ddaPoints = scene.buildDdaPoints();
    std::vector<Vec2> bresPoints = scene.buildBresenhamPoints();

    std::cout << "[Compare] DDA points: " << ddaPoints.size()
              << " | Bresenham points: " << bresPoints.size() << std::endl;
}
