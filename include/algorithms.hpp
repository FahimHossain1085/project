#pragma once

#include <vector>
#include "math2d.hpp"

std::vector<Vec2> ddaLine(const Vec2& start, const Vec2& end);
std::vector<Vec2> bresenhamLine(const Vec2& start, const Vec2& end);
std::vector<Vec2> midpointCircle(const Vec2& center, int radius);
