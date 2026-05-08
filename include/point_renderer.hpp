#pragma once

#include <string>
#include <vector>
#include "glad.h"
#include "math2d.hpp"
#include "shader.hpp"

class PointRenderer
{
public:
    bool init(const char* vertexPath, const char* fragmentPath, std::string* error);
    void shutdown();

    void setViewport(int width, int height);

    void clearPoints();
    void setPoints(const std::vector<Vec2>& points);
    void addPoint(float x, float y);

    void draw(const Mat3& mvp, const Vec4& color, float pointSize);
    void drawPoint(float x, float y, const Mat3& mvp, const Vec4& color, float pointSize);

private:
    void uploadVertices(const std::vector<Vec2>& vertices);
    void applyCommonUniforms(const Mat3& mvp, const Vec4& color, float pointSize);

    Vec2 m_aspect{1.0f, 1.0f};
    std::vector<Vec2> m_points;
    std::vector<Vec2> m_singlePoint;
    bool m_dirty = false;

    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    Shader m_shader;
};
