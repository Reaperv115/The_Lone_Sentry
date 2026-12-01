#pragma once
#include "glm/glm.hpp"
#include "Camera/Camera.h"

struct GLFWwindow;

namespace Tools
{
	class Utilities
	{
	public:
		Utilities() = default;
		~Utilities() = default;

		static glm::vec2 GetMouseWorldPos(GLFWwindow* window);
	};
}

