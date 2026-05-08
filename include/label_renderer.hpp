#pragma once

#include <vector>
#include "math2d.hpp"

class LabelRenderer
{
public:
    std::vector<Vec2> buildAxisLabels(float extent, float size) const;

private:
    void appendLine(std::vector<Vec2>& points, const Vec2& a, const Vec2& b, float step) const;
    void appendX(std::vector<Vec2>& points, const Vec2& center, float size) const;
    void appendY(std::vector<Vec2>& points, const Vec2& center, float size) const;
    void appendO(std::vector<Vec2>& points, const Vec2& center, float size) const;
};
