#pragma once

#include <memory>
#include <vector>
#include "shape.hpp"
#include "math2d.hpp"

struct ShapeRenderBatch
{
    std::vector<Vec2> points;
    Vec4 color;
    float pointSize = 6.0f;
    int shapeId = 0;
    ShapeType type = ShapeType::Polygon;
    bool selected = false;
};

class ShapeManager
{
public:
    void setGridHalfSize(int halfSize);
    int gridHalfSize() const;

    void clear();
    void addShape(std::unique_ptr<Shape> shape);

    const std::vector<std::unique_ptr<Shape>>& shapes() const;
    std::vector<std::unique_ptr<Shape>>& shapes();
    void clearSelection();
    bool selectNearest(const Vec2& gridPoint, float threshold);
    int selectedId() const;
    bool removeShapeById(int id);
    void translateSelected(float tx, float ty);
    void rotateSelected(float degrees);
    void rotateSelectedAround(const Vec2& pivot, float degrees);
    void scaleSelected(float sx, float sy);
    void scaleSelectedAround(const Vec2& pivot, float sx, float sy);
    void reflectSelectedX();
    void reflectSelectedY();
    void reflectSelectedOrigin();
    void reflectSelectedYEqualsX();
    void shearSelected(float shx, float shy);

    std::vector<ShapeRenderBatch> buildRenderBatches() const;

private:
    int m_gridHalfSize = 50;
    std::vector<std::unique_ptr<Shape>> m_shapes;
};
