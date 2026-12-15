#version 410 core

layout(location = 0) out vec4 color;

in vec3 fragColor;

void main()
{
	color = vec4(0.5f, 0.5f, 0.5f, 1.0f);
}