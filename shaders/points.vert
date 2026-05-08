#version 330 core
layout (location = 0) in vec2 aPos;

uniform mat3 uMvp;
uniform vec2 uAspect;
uniform float uPointSize;

void main()
{
    vec3 world = uMvp * vec3(aPos, 1.0);
    vec2 ndc = vec2(world.x * uAspect.x, world.y * uAspect.y);
    gl_Position = vec4(ndc, 0.0, 1.0);
    gl_PointSize = uPointSize;
}
