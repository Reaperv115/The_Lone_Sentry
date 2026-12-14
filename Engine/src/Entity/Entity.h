#pragma once
#include "Transform.h"

struct GLFWwindow;

namespace Engine
{
	struct Entity
	{
	protected:
		virtual void OnInit() = 0;

		// basic update function for all entities
		virtual void OnUpdate(float dt) = 0;

		// update function for entities that require window input
		virtual void OnUpdate(GLFWwindow* window, float dt){}

		// update function for entities that require player position
		virtual void OnUpdate(const glm::vec3& playerposition, float dt){}
		virtual void OnRender() = 0;
		Transform::Transform m_transform;
	};
}