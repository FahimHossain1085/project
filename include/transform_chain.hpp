#pragma once

#include <vector>
#include "matrix3x3.hpp"

class TransformChain
{
public:
    void clear();

    void translate(float tx, float ty);
    void rotate(float degrees);
    void scale(float sx, float sy);
    void shear(float shx, float shy);
    void reflect(bool reflectX, bool reflectY);

    Matrix3x3 compose() const;
    const std::vector<Matrix3x3>& history() const;

private:
    std::vector<Matrix3x3> m_steps;
};
