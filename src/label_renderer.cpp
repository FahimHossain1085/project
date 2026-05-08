#include "label_renderer.hpp"
#include <cmath>

std::vector<Vec2> LabelRenderer::buildAxisLabels(float extent, float size) const
{
    std::vector<Vec2> points;
    float step = size * 0.15f;

    appendX(points, Vec2{extent, 0.02f}, size);
    appendY(points, Vec2{0.02f, extent}, size);
    appendO(points, Vec2{0.03f, 0.03f}, size * 0.9f);

    return points;
}

void LabelRenderer::appendLine(std::vector<Vec2>& points, const Vec2& a, const Vec2& b, float step) const
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float len = std::sqrt(dx * dx + dy * dy);
    int steps = len > 0.0f ? static_cast<int>(len / step) + 1 : 1;

    for (int i = 0; i <= steps; ++i)
    {
        float t = static_cast<float>(i) / static_cast<float>(steps);
        points.push_back(Vec2{a.x + dx * t, a.y + dy * t});
    }
}

void LabelRenderer::appendX(std::vector<Vec2>& points, const Vec2& center, float size) const
{
    float h = size * 0.5f;
    appendLine(points, Vec2{center.x - h, center.y - h}, Vec2{center.x + h, center.y + h}, size * 0.12f);
    appendLine(points, Vec2{center.x - h, center.y + h}, Vec2{center.x + h, center.y - h}, size * 0.12f);
}

void LabelRenderer::appendY(std::vector<Vec2>& points, const Vec2& center, float size) const
{
    float h = size * 0.5f;
    appendLine(points, Vec2{center.x - h, center.y + h}, Vec2{center.x, center.y}, size * 0.12f);
    appendLine(points, Vec2{center.x + h, center.y + h}, Vec2{center.x, center.y}, size * 0.12f);
    appendLine(points, Vec2{center.x, center.y}, Vec2{center.x, center.y - h}, size * 0.12f);
}

void LabelRenderer::appendO(std::vector<Vec2>& points, const Vec2& center, float size) const
{
    float h = size * 0.5f;
    appendLine(points, Vec2{center.x - h, center.y - h}, Vec2{center.x + h, center.y - h}, size * 0.12f);
    appendLine(points, Vec2{center.x + h, center.y - h}, Vec2{center.x + h, center.y + h}, size * 0.12f);
    appendLine(points, Vec2{center.x + h, center.y + h}, Vec2{center.x - h, center.y + h}, size * 0.12f);
    appendLine(points, Vec2{center.x - h, center.y + h}, Vec2{center.x - h, center.y - h}, size * 0.12f);
}
