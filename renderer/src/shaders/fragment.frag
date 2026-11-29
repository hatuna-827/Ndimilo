#version 450 core

in vec3 color;
out vec4 FragColor;

uniform vec4 colorFilter;

void main()
{
    FragColor = vec4(color, 1.0) * colorFilter;
}