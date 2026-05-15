#include "scene.hpp"
#include <algorithm>

Scene::Scene()
{
    reset();
}

void Scene::reset()
{
    m_algorithm = Algorithm::DDA;
    m_showGrid = true;
    m_showAxes = true;
    m_compareMode = false;

    m_lineStart = Vec2{-30.0f, -15.0f};
    m_lineEnd = Vec2{30.0f, 15.0f};
    m_circleCenter = Vec2{0.0f, 0.0f};
    m_circleRadius = 20;

    m_translate = Vec2{0.0f, 0.0f};
    m_rotation = 0.0f;
    m_scale = Vec2{1.0f, 1.0f};
    m_shear = Vec2{0.0f, 0.0f};
    m_reflectX = false;
    m_reflectY = false;
}

void Scene::setAlgorithm(Algorithm algo)
{
    m_algorithm = algo;
}

Scene::Algorithm Scene::algorithm() const
{
    return m_algorithm;
}

void Scene::toggleCompareMode()
{
    m_compareMode = !m_compareMode;
}

bool Scene::compareMode() const
{
    return m_compareMode;
}

void Scene::toggleGrid()
{
    m_showGrid = !m_showGrid;
}

void Scene::toggleAxes()
{
    m_showAxes = !m_showAxes;
}

bool Scene::showGrid() const
{
    return m_showGrid;
}

bool Scene::showAxes() const
{
    return m_showAxes;
}

void Scene::nudgeTranslation(float dx, float dy)
{
    m_translate.x += dx;
    m_translate.y += dy;
}

void Scene::nudgeRotation(float degrees)
{
    m_rotation += degrees;
}

void Scene::nudgeScale(float delta)
{
    m_scale.x = std::max(0.05f, m_scale.x + delta);
    m_scale.y = std::max(0.05f, m_scale.y + delta);
}

void Scene::nudgeShear(float dx, float dy)
{
    m_shear.x += dx;
    m_shear.y += dy;
}

void Scene::toggleReflectX()
{
    m_reflectX = !m_reflectX;
}

void Scene::toggleReflectY()
{
    m_reflectY = !m_reflectY;
}

void Scene::moveLineStart(int dx, int dy)
{
    m_lineStart.x += static_cast<float>(dx);
    m_lineStart.y += static_cast<float>(dy);
}

void Scene::moveLineEnd(int dx, int dy)
{
    m_lineEnd.x += static_cast<float>(dx);
    m_lineEnd.y += static_cast<float>(dy);
}

void Scene::setLineStartEnd(const Vec2& start, const Vec2& end)
{
    m_lineStart = start;
    m_lineEnd = end;
}

const Vec2& Scene::lineStart() const
{
    return m_lineStart;
}

const Vec2& Scene::lineEnd() const
{
    return m_lineEnd;
}

void Scene::moveCircleCenter(int dx, int dy)
{
    m_circleCenter.x += static_cast<float>(dx);
    m_circleCenter.y += static_cast<float>(dy);
}

void Scene::changeCircleRadius(int dr)
{
    m_circleRadius = std::max(1, m_circleRadius + dr);
}

const Vec2& Scene::circleCenter() const
{
    return m_circleCenter;
}

int Scene::circleRadius() const
{
    return m_circleRadius;
}

std::vector<Vec2> Scene::buildAlgorithmPoints() const
{
    return buildWorldPoints(m_algorithm);
}

std::vector<Vec2> Scene::buildAlgorithmPointsLimited(std::size_t limit) const
{
    return buildWorldPointsLimited(m_algorithm, limit);
}

std::vector<Vec2> Scene::buildDdaPoints() const
{
    return buildWorldPoints(Algorithm::DDA);
}

std::vector<Vec2> Scene::buildDdaPointsLimited(std::size_t limit) const
{
    return buildWorldPointsLimited(Algorithm::DDA, limit);
}

std::vector<Vec2> Scene::buildBresenhamPoints() const
{
    return buildWorldPoints(Algorithm::Bresenham);
}

std::vector<Vec2> Scene::buildBresenhamPointsLimited(std::size_t limit) const
{
    return buildWorldPointsLimited(Algorithm::Bresenham, limit);
}

std::vector<Vec2> Scene::buildCirclePoints() const
{
    return buildWorldPoints(Algorithm::Circle);
}

std::vector<Vec2> Scene::buildGridLines() const
{
    std::vector<Vec2> lines;
    lines.reserve((kGridHalfSize * 2 + 2) * 4);

    for (int i = -kGridHalfSize; i <= kGridHalfSize; i += 5)
    {
        float v = static_cast<float>(i);
        lines.push_back(toWorld(Vec2{v, -static_cast<float>(kGridHalfSize)}));
        lines.push_back(toWorld(Vec2{v, static_cast<float>(kGridHalfSize)}));

        lines.push_back(toWorld(Vec2{-static_cast<float>(kGridHalfSize), v}));
        lines.push_back(toWorld(Vec2{static_cast<float>(kGridHalfSize), v}));
    }

    return lines;
}

std::vector<Vec2> Scene::buildXAxisLines() const
{
    std::vector<Vec2> lines;
    lines.push_back(toWorld(Vec2{-static_cast<float>(kGridHalfSize), 0.0f}));
    lines.push_back(toWorld(Vec2{static_cast<float>(kGridHalfSize), 0.0f}));
    return lines;
}

std::vector<Vec2> Scene::buildYAxisLines() const
{
    std::vector<Vec2> lines;
    lines.push_back(toWorld(Vec2{0.0f, -static_cast<float>(kGridHalfSize)}));
    lines.push_back(toWorld(Vec2{0.0f, static_cast<float>(kGridHalfSize)}));
    return lines;
}

Mat3 Scene::modelMatrix() const
{
    Mat3 reflect = Mat3::reflection(m_reflectX, m_reflectY);
    Mat3 scale = Mat3::scaling(m_scale.x, m_scale.y);
    Mat3 shear = Mat3::shear(m_shear.x, m_shear.y);
    Mat3 rotation = Mat3::rotation(m_rotation);
    Mat3 translation = Mat3::translation(m_translate.x, m_translate.y);

    Mat3 model = Mat3::multiply(translation,
                    Mat3::multiply(rotation,
                    Mat3::multiply(shear,
                    Mat3::multiply(scale, reflect))));

    return model;
}

Vec2 Scene::toWorld(const Vec2& gridPoint) const
{
    float scale = 1.0f / static_cast<float>(kGridHalfSize);
    return Vec2{gridPoint.x * scale, gridPoint.y * scale};
}

Vec2 Scene::gridToWorldPoint(const Vec2& gridPoint) const
{
    return toWorld(gridPoint);
}

std::vector<Vec2> Scene::gridToWorldPoints(const std::vector<Vec2>& gridPoints) const
{
    std::vector<Vec2> worldPoints;
    worldPoints.reserve(gridPoints.size());
    for (const Vec2& p : gridPoints)
    {
        worldPoints.push_back(toWorld(p));
    }
    return worldPoints;
}

std::vector<Vec2> Scene::buildWorldPoints(Algorithm algo) const
{
    std::vector<Vec2> gridPoints;

    switch (algo)
    {
        case Algorithm::DDA:
            gridPoints = DdaLine::generate(m_lineStart, m_lineEnd);
            break;
        case Algorithm::Bresenham:
            gridPoints = BresenhamLine::generate(m_lineStart, m_lineEnd);
            break;
        case Algorithm::Circle:
            gridPoints = MidpointCircle::generate(m_circleCenter, m_circleRadius);
            break;
    }

    std::vector<Vec2> worldPoints;
    worldPoints.reserve(gridPoints.size());
    for (const Vec2& p : gridPoints)
    {
        worldPoints.push_back(toWorld(p));
    }

    return worldPoints;
}

std::vector<Vec2> Scene::buildWorldPointsLimited(Algorithm algo, std::size_t limit) const
{
    std::vector<Vec2> points = buildWorldPoints(algo);
    if (points.size() > limit)
    {
        points.resize(limit);
    }
    return points;
}
