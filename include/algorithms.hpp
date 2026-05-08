#pragma once

#include <vector>
#include "math2d.hpp"

// DDA line algorithm: returns grid-space points for the line.
std::vector<Vec2> ddaLine(const Vec2& start, const Vec2& end);

class DdaLine
{
public:
	// Generates grid-space points using DDA between any two coordinates.
	static std::vector<Vec2> generate(const Vec2& start, const Vec2& end);
};
std::vector<Vec2> bresenhamLine(const Vec2& start, const Vec2& end);

class BresenhamLine
{
public:
	// Generates grid-space points using integer Bresenham between any two coordinates.
	static std::vector<Vec2> generate(const Vec2& start, const Vec2& end);
};
std::vector<Vec2> midpointCircle(const Vec2& center, int radius);

class MidpointCircle
{
public:
	// Generates grid-space points using midpoint circle with 8-way symmetry.
	static std::vector<Vec2> generate(const Vec2& center, int radius);
};
