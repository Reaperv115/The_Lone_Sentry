#pragma once
#include "glm/glm.hpp"

namespace Transform
{
	struct Transform
	{
		glm::mat4 m_worldmatrix = glm::mat4(1.0f);
		glm::vec3 m_position = glm::vec3(0.0f, 0.0f, 0.0f);
		glm::vec3 m_rotation = glm::vec3(0.0f, 0.0f, 0.0f);
		float m_scalar = 1.0f;
		float m_rotationAngle = 0.0f;

		Transform()
		{

		}
		Transform(glm::vec3 position)
			: m_position(position)
		{

		}
	};
}