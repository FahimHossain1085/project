#include "grid_renderer.hpp"
#include <algorithm>

bool GridRenderer::init(const char* vertexPath, const char* fragmentPath, std::string* error)
{
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vec2), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);

    if (!m_shader.loadFromFiles(vertexPath, fragmentPath, error))
    {
        return false;
    }

    rebuild();
    return true;
}

void GridRenderer::shutdown()
{
    m_shader.destroy();

    if (m_vbo != 0)
    {
        glDeleteBuffers(1, &m_vbo);
        m_vbo = 0;
    }

    if (m_vao != 0)
    {
        glDeleteVertexArrays(1, &m_vao);
        m_vao = 0;
    }
}

void GridRenderer::setViewport(int width, int height)
{
    if (width <= 0 || height <= 0)
    {
        m_aspect = Vec2{1.0f, 1.0f};
        return;
    }

    float w = static_cast<float>(width);
    float h = static_cast<float>(height);
    if (w >= h)
    {
        m_aspect = Vec2{h / w, 1.0f};
    }
    else
    {
        m_aspect = Vec2{1.0f, w / h};
    }
}

void GridRenderer::setSettings(const GridSettings& settings)
{
    m_settings = settings;
    m_settings.halfSize = std::max(1, m_settings.halfSize);
    m_settings.minorStep = std::max(1, m_settings.minorStep);
    m_settings.majorStep = std::max(1, m_settings.majorStep);
    m_settings.originSize = std::max(1, m_settings.originSize);
    rebuild();
}

void GridRenderer::drawMinorGrid(const Mat3& mvp, const Vec4& color, float lineWidth)
{
    if (m_minorLines.empty())
    {
        return;
    }

    uploadVertices(m_minorLines);
    applyCommonUniforms(mvp, color);

    glLineWidth(lineWidth);
    glBindVertexArray(m_vao);
    glDrawArrays(GL_LINES, 0, static_cast<int>(m_minorLines.size()));
}

void GridRenderer::drawMajorGrid(const Mat3& mvp, const Vec4& color, float lineWidth)
{
    if (m_majorLines.empty())
    {
        return;
    }

    uploadVertices(m_majorLines);
    applyCommonUniforms(mvp, color);

    glLineWidth(lineWidth);
    glBindVertexArray(m_vao);
    glDrawArrays(GL_LINES, 0, static_cast<int>(m_majorLines.size()));
}

void GridRenderer::drawAxes(const Mat3& mvp, const Vec4& xColor, const Vec4& yColor, float lineWidth)
{
    if (!m_xAxis.empty())
    {
        uploadVertices(m_xAxis);
        applyCommonUniforms(mvp, xColor);
        glLineWidth(lineWidth);
        glBindVertexArray(m_vao);
        glDrawArrays(GL_LINES, 0, static_cast<int>(m_xAxis.size()));
    }

    if (!m_yAxis.empty())
    {
        uploadVertices(m_yAxis);
        applyCommonUniforms(mvp, yColor);
        glLineWidth(lineWidth);
        glBindVertexArray(m_vao);
        glDrawArrays(GL_LINES, 0, static_cast<int>(m_yAxis.size()));
    }
}

void GridRenderer::drawOrigin(const Mat3& mvp, const Vec4& color, float lineWidth)
{
    if (m_origin.empty())
    {
        return;
    }

    uploadVertices(m_origin);
    applyCommonUniforms(mvp, color);

    glLineWidth(lineWidth);
    glBindVertexArray(m_vao);
    glDrawArrays(GL_LINES, 0, static_cast<int>(m_origin.size()));
}

void GridRenderer::rebuild()
{
    m_minorLines.clear();
    m_majorLines.clear();
    m_xAxis.clear();
    m_yAxis.clear();
    m_origin.clear();

    const int half = m_settings.halfSize;
    const int minorStep = m_settings.minorStep;
    const int majorStep = m_settings.majorStep;

    for (int i = -half; i <= half; i += minorStep)
    {
        float v = static_cast<float>(i);
        m_minorLines.push_back(toWorld(Vec2{v, -static_cast<float>(half)}));
        m_minorLines.push_back(toWorld(Vec2{v, static_cast<float>(half)}));

        m_minorLines.push_back(toWorld(Vec2{-static_cast<float>(half), v}));
        m_minorLines.push_back(toWorld(Vec2{static_cast<float>(half), v}));
    }

    for (int i = -half; i <= half; i += majorStep)
    {
        float v = static_cast<float>(i);
        m_majorLines.push_back(toWorld(Vec2{v, -static_cast<float>(half)}));
        m_majorLines.push_back(toWorld(Vec2{v, static_cast<float>(half)}));

        m_majorLines.push_back(toWorld(Vec2{-static_cast<float>(half), v}));
        m_majorLines.push_back(toWorld(Vec2{static_cast<float>(half), v}));
    }

    m_xAxis.push_back(toWorld(Vec2{-static_cast<float>(half), 0.0f}));
    m_xAxis.push_back(toWorld(Vec2{static_cast<float>(half), 0.0f}));

    m_yAxis.push_back(toWorld(Vec2{0.0f, -static_cast<float>(half)}));
    m_yAxis.push_back(toWorld(Vec2{0.0f, static_cast<float>(half)}));

    float o = static_cast<float>(m_settings.originSize);
    m_origin.push_back(toWorld(Vec2{-o, 0.0f}));
    m_origin.push_back(toWorld(Vec2{o, 0.0f}));
    m_origin.push_back(toWorld(Vec2{0.0f, -o}));
    m_origin.push_back(toWorld(Vec2{0.0f, o}));
}

Vec2 GridRenderer::toWorld(const Vec2& gridPoint) const
{
    float scale = 1.0f / static_cast<float>(m_settings.halfSize);
    return Vec2{gridPoint.x * scale, gridPoint.y * scale};
}

void GridRenderer::uploadVertices(const std::vector<Vec2>& vertices)
{
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<long long>(vertices.size() * sizeof(Vec2)),
                 vertices.data(),
                 GL_DYNAMIC_DRAW);
}

void GridRenderer::applyCommonUniforms(const Mat3& mvp, const Vec4& color)
{
    m_shader.use();
    m_shader.setMat3("uMvp", mvp);
    m_shader.setVec2("uAspect", m_aspect);
    m_shader.setVec4("uColor", color);
}
