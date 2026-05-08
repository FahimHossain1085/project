#include "renderer.hpp"

static const char* kVertexShader = "#version 330 core\n"
    "layout (location = 0) in vec2 aPos;\n"
    "uniform mat3 uMvp;\n"
    "uniform vec2 uAspect;\n"
    "uniform float uPointSize;\n"
    "void main()\n"
    "{\n"
    "    vec3 world = uMvp * vec3(aPos, 1.0);\n"
    "    vec2 ndc = vec2(world.x * uAspect.x, world.y * uAspect.y);\n"
    "    gl_Position = vec4(ndc, 0.0, 1.0);\n"
    "    gl_PointSize = uPointSize;\n"
    "}\n";

static const char* kFragmentShader = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "uniform vec4 uColor;\n"
    "void main()\n"
    "{\n"
    "    FragColor = uColor;\n"
    "}\n";

bool Renderer::init(std::string* error)
{
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vec2), reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);

    if (!m_shader.loadFromSource(kVertexShader, kFragmentShader, error))
    {
        return false;
    }

    glEnable(GL_PROGRAM_POINT_SIZE);
    return true;
}

void Renderer::shutdown()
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

void Renderer::setViewport(int width, int height)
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

void Renderer::beginFrame(const Vec4& clearColor)
{
    glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::drawPoints(const std::vector<Vec2>& points, const Mat3& mvp, const Vec4& color, float pointSize)
{
    if (points.empty())
    {
        return;
    }

    uploadVertices(points);
    m_shader.use();
    m_shader.setMat3("uMvp", mvp);
    m_shader.setVec2("uAspect", m_aspect);
    m_shader.setVec4("uColor", color);
    m_shader.setFloat("uPointSize", pointSize);

    glBindVertexArray(m_vao);
    glDrawArrays(GL_POINTS, 0, static_cast<int>(points.size()));
}

void Renderer::drawLines(const std::vector<Vec2>& lines, const Mat3& mvp, const Vec4& color, float lineWidth)
{
    if (lines.empty())
    {
        return;
    }

    uploadVertices(lines);
    m_shader.use();
    m_shader.setMat3("uMvp", mvp);
    m_shader.setVec2("uAspect", m_aspect);
    m_shader.setVec4("uColor", color);
    m_shader.setFloat("uPointSize", 1.0f);

    glLineWidth(lineWidth);
    glBindVertexArray(m_vao);
    glDrawArrays(GL_LINES, 0, static_cast<int>(lines.size()));
}

void Renderer::uploadVertices(const std::vector<Vec2>& vertices)
{
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<long long>(vertices.size() * sizeof(Vec2)),
                 vertices.data(),
                 GL_DYNAMIC_DRAW);
}
