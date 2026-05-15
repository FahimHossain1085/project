#include "render_system.hpp"

void RenderSystem::setTheme(const Theme& theme)
{
    m_theme = theme;
}

const Theme& RenderSystem::theme() const
{
    return m_theme;
}

void RenderSystem::setLabelPoints(std::vector<Vec2> points)
{
    m_labelPoints = std::move(points);
}

void RenderSystem::render(GridRenderer& grid,
                          PointRenderer& points,
                          const Scene& scene,
                          const SceneManager& sceneManager,
                          const MouseController& mouse,
                          const AlgorithmComparisonSystem& comparison,
                          const AlgorithmPlaybackController& playback,
                          const CircleVisualizationSystem& circleViz,
                          const Mat3& view,
                          const Mat3& mvp)
{
    if (scene.showGrid())
    {
        grid.drawMinorGrid(view, m_theme.minorGridColor, m_theme.minorGridWidth);
        grid.drawMajorGrid(view, m_theme.majorGridColor, m_theme.majorGridWidth);
    }

    if (scene.showAxes())
    {
        grid.drawAxes(view, m_theme.xAxisColor, m_theme.yAxisColor, m_theme.axisWidth);
        grid.drawOrigin(view, m_theme.originColor, m_theme.originWidth);
    }

    if (!m_labelPoints.empty())
    {
        points.setPoints(m_labelPoints);
        points.draw(view, m_theme.labelColor, m_theme.labelPointSize);
    }

    if (scene.compareMode() && scene.algorithm() != Scene::Algorithm::Circle)
    {
        for (const ComparisonBatch& batch : comparison.batches())
        {
            points.setPoints(batch.points);
            points.draw(mvp, batch.color, batch.pointSize);
        }
    }
    else
    {
        if (scene.algorithm() == Scene::Algorithm::Circle && circleViz.enabled() && circleViz.hasSession())
        {
            CircleRenderData data = circleViz.buildRenderData(scene, playback);
            if (data.valid)
            {
                points.setPoints(data.outline);
                points.draw(mvp, m_theme.circleOutlineColor, m_theme.circleOutlinePointSize);

                points.setPoints(data.symmetryPoints);
                points.draw(mvp, m_theme.circleSymmetryColor, m_theme.circleGeneratedPointSize);

                points.setPoints(data.basePoints);
                points.draw(mvp, m_theme.circleBaseColor, m_theme.circleGeneratedPointSize);

                points.setPoints(data.activeSymmetry);
                points.draw(mvp, m_theme.circleActiveSymmetryColor, m_theme.circleActivePointSize);

                points.setPoints(data.activeBase);
                points.draw(mvp, m_theme.circleActiveBaseColor, m_theme.circleActivePointSize);
            }
        }
        else
        {
            if (playback.enabled())
            {
                points.setPoints(scene.buildAlgorithmPointsLimited(playback.renderCount()));
            }
            else
            {
                points.setPoints(scene.buildAlgorithmPoints());
            }
            points.draw(mvp, m_theme.algoColor, m_theme.algoPointSize);
        }
    }

    for (const ShapeRenderBatch& batch : sceneManager.buildRenderBatches())
    {
        if (batch.selected)
        {
            points.setPoints(batch.points);
            points.draw(view, m_theme.selectedGlow, batch.pointSize + m_theme.selectedGlowExtra);
        }

        points.setPoints(batch.points);
        points.draw(view, batch.color, batch.pointSize);
    }

    const Shape* activeShape = sceneManager.activeShape();
    if (activeShape)
    {
        std::vector<Vec2> control = activeShape->controlPoints();
        if (!control.empty())
        {
            m_originalWorld.clear();
            m_transformedWorld.clear();
            m_originalWorld.reserve(control.size());
            m_transformedWorld.reserve(control.size());

            float scale = 1.0f / static_cast<float>(sceneManager.gridHalfSize());
            for (const Vec2& p : control)
            {
                Vec2 world{p.x * scale, p.y * scale};
                m_originalWorld.push_back(world);
                Vec2 transformed = activeShape->transform().apply(p);
                m_transformedWorld.push_back(Vec2{transformed.x * scale, transformed.y * scale});
            }

            points.setPoints(m_originalWorld);
            points.draw(view, m_theme.ghostColor, m_theme.ghostPointSize);
            points.setPoints(m_transformedWorld);
            points.draw(view, m_theme.transformedColor, m_theme.transformedPointSize);
        }
    }

    if (mouse.hasPreview())
    {
        points.setPoints(mouse.previewWorldPoints());
        points.draw(view, m_theme.previewColor, m_theme.previewPointSize);
    }
}
