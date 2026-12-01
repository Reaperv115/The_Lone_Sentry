#pragma once
#include "Transform.h"

struct GLFWwindow;

namespace Engine
{
	struct Entity
	{
	protected:
		virtual void OnInit() = 0;
		virtual void OnUpdate(float dt) = 0;
		virtual void OnUpdate(GLFWwindow* window, float dt) = 0;
		virtual void OnRender() = 0;
		Transform::Transform m_transform;
	};
}