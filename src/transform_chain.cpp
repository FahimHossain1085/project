#include "transform_chain.hpp"

void TransformChain::clear()
{
    m_steps.clear();
}

void TransformChain::translate(float tx, float ty)
{
    m_steps.push_back(Matrix3x3::translation(tx, ty));
}

void TransformChain::rotate(float degrees)
{
    m_steps.push_back(Matrix3x3::rotation(degrees));
}

void TransformChain::scale(float sx, float sy)
{
    m_steps.push_back(Matrix3x3::scaling(sx, sy));
}

void TransformChain::shear(float shx, float shy)
{
    m_steps.push_back(Matrix3x3::shear(shx, shy));
}

void TransformChain::reflect(bool reflectX, bool reflectY)
{
    m_steps.push_back(Matrix3x3::reflection(reflectX, reflectY));
}

Matrix3x3 TransformChain::compose() const
{
    Matrix3x3 result = Matrix3x3::identity();
    for (const Matrix3x3& step : m_steps)
    {
        result = Matrix3x3::multiply(step, result);
    }
    return result;
}

const std::vector<Matrix3x3>& TransformChain::history() const
{
    return m_steps;
}
