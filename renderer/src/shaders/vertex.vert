#version 450 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;

out vec3 color;

void main()
{
    vec4 position = vec4(aPos, 1.0);
    color = aColor;
    gl_Position = position;
}