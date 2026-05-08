#include "shape_manager.hpp"
#include <algorithm>

void ShapeManager::setGridHalfSize(int halfSize)
{
    m_gridHalfSize = std::max(1, halfSize);
}

int ShapeManager::gridHalfSize() const
{
    return m_gridHalfSize;
}

void ShapeManager::clear()
{
    m_shapes.clear();
}

void ShapeManager::addShape(std::unique_ptr<Shape> shape)
{
    if (shape)
    {
        m_shapes.push_back(std::move(shape));
    }
}

const std::vector<std::unique_ptr<Shape>>& ShapeManager::shapes() const
{
    return m_shapes;
}

std::vector<std::unique_ptr<Shape>>& ShapeManager::shapes()
{
    return m_shapes;
}

void ShapeManager::clearSelection()
{
    for (const auto& shape : m_shapes)
    {
        if (shape)
        {
            shape->setSelected(false);
        }
    }
}

bool ShapeManager::selectNearest(const Vec2& gridPoint, float threshold)
{
    int bestId = -1;
    float bestDist2 = threshold * threshold;

    for (const auto& shape : m_shapes)
    {
        if (!shape)
        {
            continue;
        }

        const std::vector<Vec2> points = shape->buildPoints();
        for (const Vec2& p : points)
        {
            float dx = p.x - gridPoint.x;
            float dy = p.y - gridPoint.y;
            float dist2 = dx * dx + dy * dy;
            if (dist2 <= bestDist2)
            {
                bestDist2 = dist2;
                bestId = shape->id();
            }
        }
    }

    bool found = false;
    for (const auto& shape : m_shapes)
    {
        if (shape)
        {
            bool selected = shape->id() == bestId && bestId != -1;
            shape->setSelected(selected);
            found = found || selected;
        }
    }

    return found;
}

int ShapeManager::selectedId() const
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            return shape->id();
        }
    }
    return -1;
}

bool ShapeManager::removeShapeById(int id)
{
    auto it = std::remove_if(m_shapes.begin(), m_shapes.end(),
        [id](const std::unique_ptr<Shape>& shape)
        {
            return shape && shape->id() == id;
        });

    bool removed = it != m_shapes.end();
    m_shapes.erase(it, m_shapes.end());
    return removed;
}

void ShapeManager::translateSelected(float tx, float ty)
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            shape->translate(tx, ty);
        }
    }
}

void ShapeManager::rotateSelected(float degrees)
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            shape->rotate(degrees);
        }
    }
}

void ShapeManager::rotateSelectedAround(const Vec2& pivot, float degrees)
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            shape->rotateAround(pivot, degrees);
        }
    }
}

void ShapeManager::scaleSelected(float sx, float sy)
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            shape->scale(sx, sy);
        }
    }
}

void ShapeManager::scaleSelectedAround(const Vec2& pivot, float sx, float sy)
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            shape->scaleAround(pivot, sx, sy);
        }
    }
}

void ShapeManager::reflectSelectedX()
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            shape->reflectX();
        }
    }
}

void ShapeManager::reflectSelectedY()
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            shape->reflectY();
        }
    }
}

void ShapeManager::reflectSelectedOrigin()
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            shape->reflectOrigin();
        }
    }
}

void ShapeManager::reflectSelectedYEqualsX()
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            shape->reflectYEqualsX();
        }
    }
}

void ShapeManager::shearSelected(float shx, float shy)
{
    for (const auto& shape : m_shapes)
    {
        if (shape && shape->selected())
        {
            shape->shear(shx, shy);
        }
    }
}

std::vector<ShapeRenderBatch> ShapeManager::buildRenderBatches() const
{
    std::vector<ShapeRenderBatch> batches;
    float scale = 1.0f / static_cast<float>(m_gridHalfSize);

    for (const auto& shape : m_shapes)
    {
        std::vector<Vec2> gridPoints = shape->buildPoints();
        if (gridPoints.empty())
        {
            continue;
        }

        for (Vec2& p : gridPoints)
        {
            p.x *= scale;
            p.y *= scale;
        }

        ShapeRenderBatch batch;
        batch.points = std::move(gridPoints);
        batch.color = shape->color();
        batch.pointSize = shape->pointSize();
        batch.shapeId = shape->id();
        batch.type = shape->type();
        batch.selected = shape->selected();
        batches.push_back(std::move(batch));
    }

    return batches;
}
