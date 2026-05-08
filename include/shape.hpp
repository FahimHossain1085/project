#pragma once

#include <vector>
#include "math2d.hpp"
#include "matrix3x3.hpp"
#include "transform_chain.hpp"

enum class ShapeType
{
    Point,
    Line,
    Circle,
    Triangle,
    Rectangle,
    Polygon
};

enum class LineAlgorithm
{
    DDA,
    Bresenham
};

class Shape
{
public:
    explicit Shape(ShapeType type);
    virtual ~Shape() = default;

    ShapeType type() const;

    void setId(int id);
    int id() const;

    void setColor(const Vec4& color);
    const Vec4& color() const;

    void setPointSize(float size);
    float pointSize() const;

    void setSelected(bool selected);
    bool selected() const;

    void setTransform(const Mat3& transform);
    void setTransform(const Matrix3x3& transform);
    void setTransform(const TransformChain& chain);
    const Mat3& transform() const;
    void resetTransform();
    void translate(float tx, float ty);
    void rotate(float degrees);
    void rotateAround(const Vec2& pivot, float degrees);
    void scale(float sx, float sy);
    void scaleAround(const Vec2& pivot, float sx, float sy);
    void reflectX();
    void reflectY();
    void reflectOrigin();
    void reflectYEqualsX();
    void shear(float shx, float shy);

    virtual std::vector<Vec2> buildPoints() const = 0;
    virtual std::vector<Vec2> controlPoints() const;

protected:
    std::vector<Vec2> applyTransform(const std::vector<Vec2>& points) const;

private:
    ShapeType m_type;
    int m_id = 0;
    Vec4 m_color{1.0f, 1.0f, 1.0f, 1.0f};
    float m_pointSize = 6.0f;
    bool m_selected = false;
    Mat3 m_transform = Mat3::identity();
};
