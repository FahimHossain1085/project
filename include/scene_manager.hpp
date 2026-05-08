#pragma once

#include "shape_manager.hpp"

class SceneManager
{
public:
    void setGridHalfSize(int halfSize);
    int gridHalfSize() const;

    int addShape(std::unique_ptr<Shape> shape);
    bool removeShape(int id);
    void clear();

    void clearSelection();
    bool selectNearest(const Vec2& gridPoint, float threshold);
    void selectShapeById(int id);

    int activeShapeId() const;
    Shape* activeShape();
    const Shape* activeShape() const;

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

    const std::vector<std::unique_ptr<Shape>>& shapes() const;

private:
    ShapeManager m_shapes;
    int m_nextId = 1;
    int m_activeId = -1;
};
