#pragma once

#include "math2d.hpp"

struct Theme
{
    Vec4 clearColor{0.06f, 0.07f, 0.1f, 1.0f};
    Vec4 minorGridColor{0.18f, 0.2f, 0.24f, 1.0f};
    Vec4 majorGridColor{0.25f, 0.28f, 0.34f, 1.0f};
    Vec4 xAxisColor{0.92f, 0.28f, 0.28f, 1.0f};
    Vec4 yAxisColor{0.28f, 0.9f, 0.4f, 1.0f};
    Vec4 originColor{0.95f, 0.75f, 0.25f, 1.0f};
    Vec4 algoColor{1.0f, 0.85f, 0.2f, 1.0f};
    Vec4 labelColor{0.85f, 0.9f, 0.95f, 1.0f};
    Vec4 ghostColor{0.6f, 0.65f, 0.7f, 1.0f};
    Vec4 transformedColor{1.0f, 0.75f, 0.35f, 1.0f};
    Vec4 selectedGlow{0.95f, 0.95f, 1.0f, 1.0f};
    Vec4 previewColor{0.9f, 0.9f, 0.9f, 1.0f};
    Vec4 circleOutlineColor{1.0f, 0.85f, 0.2f, 1.0f};
    Vec4 circleBaseColor{0.2f, 0.8f, 1.0f, 1.0f};
    Vec4 circleSymmetryColor{1.0f, 0.55f, 0.2f, 1.0f};
    Vec4 circleActiveBaseColor{0.25f, 1.0f, 0.4f, 1.0f};
    Vec4 circleActiveSymmetryColor{1.0f, 0.9f, 0.35f, 1.0f};

    float minorGridWidth = 1.0f;
    float majorGridWidth = 1.0f;
    float axisWidth = 2.0f;
    float originWidth = 3.0f;

    float algoPointSize = 6.0f;
    float labelPointSize = 4.0f;
    float selectedGlowExtra = 2.0f;
    float ghostPointSize = 5.0f;
    float transformedPointSize = 6.0f;
    float previewPointSize = 4.0f;
    float circleOutlinePointSize = 3.0f;
    float circleGeneratedPointSize = 10.0f;
    float circleActivePointSize = 14.0f;
};
