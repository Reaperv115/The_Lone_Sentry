#version 410 core

layout(location = 0) out vec4 color;

in vec3 fragColor;

void main()
{
	vec3 weaponColor = vec3(0.0f, 1.0f, 0.0f);
	color = vec4(weaponColor, 1.0f);
}