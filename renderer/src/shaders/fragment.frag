#version 450 core

in vec3 color;
out vec4 FragColor;

uniform vec4 colorFilter;

uniform float millSeconds;

void main()
{
    float mills = sin(millSeconds / 1000) * 0.5 + 0.5;
    FragColor = vec4(color, 1.0) * colorFilter * mills;
}