#include "algorithms.hpp"
#include <algorithm>
#include <cmath>

static int roundToInt(float v)
{
    return static_cast<int>(std::round(v));
}

std::vector<Vec2> ddaLine(const Vec2& start, const Vec2& end)
{
    std::vector<Vec2> points;

    float dx = end.x - start.x;
    float dy = end.y - start.y;
    float steps = std::max(std::abs(dx), std::abs(dy));

    if (steps == 0.0f)
    {
        points.push_back(start);
        return points;
    }

    float xInc = dx / steps;
    float yInc = dy / steps;
    float x = start.x;
    float y = start.y;

    for (int i = 0; i <= static_cast<int>(steps); ++i)
    {
        points.push_back(Vec2{static_cast<float>(roundToInt(x)), static_cast<float>(roundToInt(y))});
        x += xInc;
        y += yInc;
    }

    return points;
}

std::vector<Vec2> DdaLine::generate(const Vec2& start, const Vec2& end)
{
    return ddaLine(start, end);
}

std::vector<Vec2> bresenhamLine(const Vec2& start, const Vec2& end)
{
    std::vector<Vec2> points;

    int x0 = roundToInt(start.x);
    int y0 = roundToInt(start.y);
    int x1 = roundToInt(end.x);
    int y1 = roundToInt(end.y);

    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx - dy;

    while (true)
    {
        points.push_back(Vec2{static_cast<float>(x0), static_cast<float>(y0)});
        if (x0 == x1 && y0 == y1)
        {
            break;
        }

        int e2 = 2 * err;
        if (e2 > -dy)
        {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx)
        {
            err += dx;
            y0 += sy;
        }
    }

    return points;
}

std::vector<Vec2> BresenhamLine::generate(const Vec2& start, const Vec2& end)
{
    // Integer decision-based line rasterization (efficient, no floating-point steps).
    return bresenhamLine(start, end);
}

static void addCircleOctants(std::vector<Vec2>& points, const Vec2& c, int x, int y)
{
    points.push_back(Vec2{c.x + x, c.y + y});
    points.push_back(Vec2{c.x - x, c.y + y});
    points.push_back(Vec2{c.x + x, c.y - y});
    points.push_back(Vec2{c.x - x, c.y - y});
    points.push_back(Vec2{c.x + y, c.y + x});
    points.push_back(Vec2{c.x - y, c.y + x});
    points.push_back(Vec2{c.x + y, c.y - x});
    points.push_back(Vec2{c.x - y, c.y - x});
}

std::vector<Vec2> midpointCircle(const Vec2& center, int radius)
{
    std::vector<Vec2> points;
    if (radius <= 0)
    {
        points.push_back(center);
        return points;
    }

    int x = 0;
    int y = radius;
    int d = 1 - radius;

    addCircleOctants(points, center, x, y);

    while (x < y)
    {
        if (d < 0)
        {
            d += 2 * x + 3;
        }
        else
        {
            d += 2 * (x - y) + 5;
            y -= 1;
        }

        x += 1;
        addCircleOctants(points, center, x, y);
    }

    return points;
}

std::vector<Vec2> MidpointCircle::generate(const Vec2& center, int radius)
{
    // Midpoint circle algorithm with 8-way symmetry (integer decision updates).
    return midpointCircle(center, radius);
}
