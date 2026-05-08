#include "scene_manager.hpp"
#include <algorithm>

void SceneManager::setGridHalfSize(int halfSize)
{
    m_shapes.setGridHalfSize(halfSize);
}

int SceneManager::gridHalfSize() const
{
    return m_shapes.gridHalfSize();
}

int SceneManager::addShape(std::unique_ptr<Shape> shape)
{
    if (!shape)
    {
        return -1;
    }

    if (shape->id() <= 0)
    {
        shape->setId(m_nextId++);
    }
    else
    {
        m_nextId = std::max(m_nextId, shape->id() + 1);
    }

    int id = shape->id();
    m_shapes.addShape(std::move(shape));
    return id;
}

bool SceneManager::removeShape(int id)
{
    bool removed = m_shapes.removeShapeById(id);
    if (removed && m_activeId == id)
    {
        m_activeId = -1;
    }
    return removed;
}

void SceneManager::clear()
{
    m_shapes.clear();
    m_activeId = -1;
}

void SceneManager::clearSelection()
{
    m_shapes.clearSelection();
    m_activeId = -1;
}

bool SceneManager::selectNearest(const Vec2& gridPoint, float threshold)
{
    bool found = m_shapes.selectNearest(gridPoint, threshold);
    m_activeId = m_shapes.selectedId();
    return found;
}

void SceneManager::selectShapeById(int id)
{
    for (auto& shape : m_shapes.shapes())
    {
        if (shape)
        {
            shape->setSelected(shape->id() == id);
        }
    }
    m_activeId = id;
}

int SceneManager::activeShapeId() const
{
    return m_activeId;
}

Shape* SceneManager::activeShape()
{
    for (auto& shape : m_shapes.shapes())
    {
        if (shape && shape->id() == m_activeId)
        {
            return shape.get();
        }
    }
    return nullptr;
}

const Shape* SceneManager::activeShape() const
{
    for (const auto& shape : m_shapes.shapes())
    {
        if (shape && shape->id() == m_activeId)
        {
            return shape.get();
        }
    }
    return nullptr;
}

void SceneManager::translateSelected(float tx, float ty)
{
    m_shapes.translateSelected(tx, ty);
}

void SceneManager::rotateSelected(float degrees)
{
    m_shapes.rotateSelected(degrees);
}

void SceneManager::rotateSelectedAround(const Vec2& pivot, float degrees)
{
    m_shapes.rotateSelectedAround(pivot, degrees);
}

void SceneManager::scaleSelected(float sx, float sy)
{
    m_shapes.scaleSelected(sx, sy);
}

void SceneManager::scaleSelectedAround(const Vec2& pivot, float sx, float sy)
{
    m_shapes.scaleSelectedAround(pivot, sx, sy);
}

void SceneManager::reflectSelectedX()
{
    m_shapes.reflectSelectedX();
}

void SceneManager::reflectSelectedY()
{
    m_shapes.reflectSelectedY();
}

void SceneManager::reflectSelectedOrigin()
{
    m_shapes.reflectSelectedOrigin();
}

void SceneManager::reflectSelectedYEqualsX()
{
    m_shapes.reflectSelectedYEqualsX();
}

void SceneManager::shearSelected(float shx, float shy)
{
    m_shapes.shearSelected(shx, shy);
}

std::vector<ShapeRenderBatch> SceneManager::buildRenderBatches() const
{
    return m_shapes.buildRenderBatches();
}

const std::vector<std::unique_ptr<Shape>>& SceneManager::shapes() const
{
    return m_shapes.shapes();
}
