#include "gepch.h"
#include "Utilities.h"

glm::vec2 Tools::Utilities::GetMouseWorldPos(GLFWwindow* window)
{
	double mousex, mousey;
	int window_width, window_height;
	glfwGetCursorPos(window, &mousex, &mousey);
	glfwGetWindowSize(window, &window_width, &window_height);

	// Normalize to [-1, 1] range to match ortho projection
	float x = (float)(mousex / window_width) * 2.0f - 1.0f;
	float y = 1.0f - (float)(mousey / window_height) * 2.0f; // flip y

	float halfwidth = Engine::Camera::GetAspectRatioStatic() * Engine::Camera::GetFoVStatic();
	float halfheight = Engine::Camera::GetFoVStatic();

	return { x * halfwidth + Engine::Camera::GetEyePositionStatic().x, 
			y * halfheight + Engine::Camera::GetEyePositionStatic().y };
}