#pragma once

#include <string>
#include <vector>
#include "glad.h"
#include "math2d.hpp"
#include "shader.hpp"

struct GridSettings
{
    int halfSize = 50;
    int minorStep = 1;
    int majorStep = 5;
    int originSize = 3;
};

class GridRenderer
{
public:
    bool init(const char* vertexPath, const char* fragmentPath, std::string* error);
    void shutdown();

    void setViewport(int width, int height);
    void setSettings(const GridSettings& settings);

    void drawMinorGrid(const Mat3& mvp, const Vec4& color, float lineWidth);
    void drawMajorGrid(const Mat3& mvp, const Vec4& color, float lineWidth);
    void drawAxes(const Mat3& mvp, const Vec4& xColor, const Vec4& yColor, float lineWidth);
    void drawOrigin(const Mat3& mvp, const Vec4& color, float lineWidth);

private:
    void rebuild();
    Vec2 toWorld(const Vec2& gridPoint) const;
    void uploadVertices(const std::vector<Vec2>& vertices);
    void applyCommonUniforms(const Mat3& mvp, const Vec4& color);

    GridSettings m_settings;
    Vec2 m_aspect{1.0f, 1.0f};

    std::vector<Vec2> m_minorLines;
    std::vector<Vec2> m_majorLines;
    std::vector<Vec2> m_xAxis;
    std::vector<Vec2> m_yAxis;
    std::vector<Vec2> m_origin;

    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    Shader m_shader;
};
