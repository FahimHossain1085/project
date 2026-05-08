#include "shader.hpp"
#include <fstream>
#include <sstream>
static bool readFileText(const char* path, std::string* out)
{
    if (!out)
    {
        return false;
    }

    std::ifstream file(path);
    if (!file.is_open())
    {
        return false;
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    *out = buffer.str();
    return true;
}

bool Shader::loadFromFiles(const char* vertexPath, const char* fragmentPath, std::string* error)
{
    std::string vertexSource;
    std::string fragmentSource;

    if (!readFileText(vertexPath, &vertexSource) || !readFileText(fragmentPath, &fragmentSource))
    {
        if (error)
        {
            *error = "Failed to read shader files.";
        }
        return false;
    }

    return loadFromSource(vertexSource.c_str(), fragmentSource.c_str(), error);
}


static bool compileShader(unsigned int shader, const char* source, std::string* error)
{
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512] = {};
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        if (error)
        {
            *error = infoLog;
        }
        return false;
    }

    return true;
}

bool Shader::loadFromSource(const char* vertexSource, const char* fragmentSource, std::string* error)
{
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    std::string vertexError;
    std::string fragmentError;
    if (!compileShader(vertexShader, vertexSource, &vertexError) ||
        !compileShader(fragmentShader, fragmentSource, &fragmentError))
    {
        if (error)
        {
            *error = !vertexError.empty() ? vertexError : fragmentError;
        }
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return false;
    }

    m_program = glCreateProgram();
    glAttachShader(m_program, vertexShader);
    glAttachShader(m_program, fragmentShader);
    glLinkProgram(m_program);

    int success = 0;
    glGetProgramiv(m_program, GL_LINK_STATUS, &success);
    if (!success)
    {
        char infoLog[512] = {};
        glGetProgramInfoLog(m_program, 512, nullptr, infoLog);
        if (error)
        {
            *error = infoLog;
        }
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(m_program);
        m_program = 0;
        return false;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    return true;
}

void Shader::use() const
{
    glUseProgram(m_program);
}

void Shader::destroy()
{
    if (m_program != 0)
    {
        glDeleteProgram(m_program);
        m_program = 0;
    }
}

void Shader::setMat3(const char* name, const Mat3& value) const
{
    int loc = glGetUniformLocation(m_program, name);
    if (loc >= 0)
    {
        glUniformMatrix3fv(loc, 1, GL_FALSE, value.m);
    }
}

void Shader::setVec2(const char* name, const Vec2& value) const
{
    int loc = glGetUniformLocation(m_program, name);
    if (loc >= 0)
    {
        glUniform2f(loc, value.x, value.y);
    }
}

void Shader::setVec4(const char* name, const Vec4& value) const
{
    int loc = glGetUniformLocation(m_program, name);
    if (loc >= 0)
    {
        glUniform4f(loc, value.r, value.g, value.b, value.a);
    }
}

void Shader::setFloat(const char* name, float value) const
{
    int loc = glGetUniformLocation(m_program, name);
    if (loc >= 0)
    {
        glUniform1f(loc, value);
    }
}
