#pragma once

#include <cstddef>
#include <vector>
#include "math2d.hpp"
#include "algorithms.hpp"

class Scene
{
public:
    enum class Algorithm
    {
        DDA,
        Bresenham,
        Circle
    };

    Scene();

    void reset();
    void setAlgorithm(Algorithm algo);
    Algorithm algorithm() const;
    void toggleCompareMode();
    bool compareMode() const;

    void toggleGrid();
    void toggleAxes();
    bool showGrid() const;
    bool showAxes() const;

    void nudgeTranslation(float dx, float dy);
    void nudgeRotation(float degrees);
    void nudgeScale(float delta);
    void nudgeShear(float dx, float dy);
    void toggleReflectX();
    void toggleReflectY();

    void moveLineStart(int dx, int dy);
    void moveLineEnd(int dx, int dy);
    void setLineStartEnd(const Vec2& start, const Vec2& end);
    const Vec2& lineStart() const;
    const Vec2& lineEnd() const;
    void moveCircleCenter(int dx, int dy);
    void changeCircleRadius(int dr);
    const Vec2& circleCenter() const;
    int circleRadius() const;

    std::vector<Vec2> buildAlgorithmPoints() const;
    std::vector<Vec2> buildAlgorithmPointsLimited(std::size_t limit) const;
    std::vector<Vec2> buildDdaPoints() const;
    std::vector<Vec2> buildDdaPointsLimited(std::size_t limit) const;
    std::vector<Vec2> buildBresenhamPoints() const;
    std::vector<Vec2> buildBresenhamPointsLimited(std::size_t limit) const;
    std::vector<Vec2> buildCirclePoints() const;
    std::vector<Vec2> buildGridLines() const;
    std::vector<Vec2> buildXAxisLines() const;
    std::vector<Vec2> buildYAxisLines() const;
    Vec2 gridToWorldPoint(const Vec2& gridPoint) const;
    std::vector<Vec2> gridToWorldPoints(const std::vector<Vec2>& gridPoints) const;

    Mat3 modelMatrix() const;

private:
    Vec2 toWorld(const Vec2& gridPoint) const;
    std::vector<Vec2> buildWorldPoints(Algorithm algo) const;
    std::vector<Vec2> buildWorldPointsLimited(Algorithm algo, std::size_t limit) const;

    Algorithm m_algorithm = Algorithm::DDA;
    bool m_showGrid = true;
    bool m_showAxes = true;
    bool m_compareMode = false;

    Vec2 m_lineStart{ -30.0f, -15.0f };
    Vec2 m_lineEnd{ 30.0f, 15.0f };

    Vec2 m_circleCenter{ 0.0f, 0.0f };
    int m_circleRadius = 20;

    Vec2 m_translate{ 0.0f, 0.0f };
    float m_rotation = 0.0f;
    Vec2 m_scale{ 1.0f, 1.0f };
    Vec2 m_shear{ 0.0f, 0.0f };
    bool m_reflectX = false;
    bool m_reflectY = false;

    static constexpr int kGridHalfSize = 50;
};
