#pragma once

#include <vector>
#include "math2d.hpp"
#include "scene.hpp"

struct ComparisonBatch
{
    std::vector<Vec2> points;
    Vec4 color;
    float pointSize = 6.0f;
    const char* label = nullptr;
};

class AlgorithmComparisonSystem
{
public:
    void setEnabled(bool enabled);
    bool enabled() const;

    void setPrintInterval(float seconds);
    void setPointLimit(int limit);
    void clearPointLimit();
    void update(float deltaTime, const Scene& scene, bool compareMode);

    const std::vector<ComparisonBatch>& batches() const;

private:
    void rebuildBatches(const Scene& scene);
    void printStats(const Scene& scene);

    bool m_enabled = true;
    float m_interval = 0.5f;
    float m_elapsed = 0.0f;
    std::vector<ComparisonBatch> m_batches;
    int m_pointLimit = -1;
};
