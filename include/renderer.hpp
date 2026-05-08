#pragma once

#include <string>
#include <vector>
#include "glad.h"
#include "math2d.hpp"
#include "shader.hpp"

class Renderer
{
public:
    bool init(std::string* error);
    void shutdown();
    void setViewport(int width, int height);

    void beginFrame(const Vec4& clearColor);
    void drawPoints(const std::vector<Vec2>& points, const Mat3& mvp, const Vec4& color, float pointSize);
    void drawLines(const std::vector<Vec2>& lines, const Mat3& mvp, const Vec4& color, float lineWidth);

private:
    void uploadVertices(const std::vector<Vec2>& vertices);

    Vec2 m_aspect{1.0f, 1.0f};
    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    Shader m_shader;
};
