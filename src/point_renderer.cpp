#include "point_renderer.hpp"

bool PointRenderer::init(const char* vertexPath, const char* fragmentPath, std::string* error)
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

    glEnable(GL_PROGRAM_POINT_SIZE);
    m_singlePoint.resize(1);
    return true;
}

void PointRenderer::shutdown()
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

void PointRenderer::setViewport(int width, int height)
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

void PointRenderer::clearPoints()
{
    m_points.clear();
    m_dirty = true;
}

void PointRenderer::setPoints(const std::vector<Vec2>& points)
{
    m_points = points;
    m_dirty = true;
}

void PointRenderer::addPoint(float x, float y)
{
    m_points.push_back(Vec2{x, y});
    m_dirty = true;
}

void PointRenderer::draw(const Mat3& mvp, const Vec4& color, float pointSize)
{
    if (m_points.empty())
    {
        return;
    }

    if (m_dirty)
    {
        uploadVertices(m_points);
        m_dirty = false;
    }

    applyCommonUniforms(mvp, color, pointSize);

    glBindVertexArray(m_vao);
    glDrawArrays(GL_POINTS, 0, static_cast<int>(m_points.size()));
}

void PointRenderer::drawPoint(float x, float y, const Mat3& mvp, const Vec4& color, float pointSize)
{
    m_singlePoint[0] = Vec2{x, y};
    uploadVertices(m_singlePoint);
    applyCommonUniforms(mvp, color, pointSize);

    glBindVertexArray(m_vao);
    glDrawArrays(GL_POINTS, 0, 1);
}

void PointRenderer::uploadVertices(const std::vector<Vec2>& vertices)
{
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<long long>(vertices.size() * sizeof(Vec2)),
                 vertices.data(),
                 GL_DYNAMIC_DRAW);
}

void PointRenderer::applyCommonUniforms(const Mat3& mvp, const Vec4& color, float pointSize)
{
    m_shader.use();
    m_shader.setMat3("uMvp", mvp);
    m_shader.setVec2("uAspect", m_aspect);
    m_shader.setVec4("uColor", color);
    m_shader.setFloat("uPointSize", pointSize);
}
