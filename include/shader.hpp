#pragma once

#include <string>
#include "glad.h"
#include "math2d.hpp"

class Shader
{
public:
    bool loadFromSource(const char* vertexSource, const char* fragmentSource, std::string* error);
    void use() const;
    void destroy();

    void setMat3(const char* name, const Mat3& value) const;
    void setVec4(const char* name, const Vec4& value) const;
    void setFloat(const char* name, float value) const;

private:
    unsigned int m_program = 0;
};
