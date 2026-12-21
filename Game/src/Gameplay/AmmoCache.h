#pragma once
#include "Core.h"
#include <glm/glm.hpp>
#include <random>
#include "Entity/Entity.h"
#include "Entity/Primitives.h"
#include "Renderer/RendererFrontend.h"
#include "Renderer/OpenGLRendererFrontend.h"
#include "GameWindowSettings.h"

namespace Gameplay
{

	class AmmoCache : public Primitives::Square, public Engine::Entity
	{
	public:
		AmmoCache();
		~AmmoCache();

		void OnInit() override;
		void OnUpdate(float dt) override;
		void OnRender() override;

		void OnUpdate(GLFWwindow* window, float dt) override {}
		void OnUpdate(const glm::vec3& playerposition, float dt) override {}

		glm::vec3& GetPosition() { return m_transform.m_position; }
		Transform::Transform& GetTransform() { return m_transform; }
		bool IsOutofBounds() const { return m_outofBounds; }
		bool GotShot() { m_gotshot = true; }
		bool DidGetShot() { return m_gotshot; }

		void Reset();
	private:
		glm::vec3 m_direction;
		glm::vec3 m_target;

		bool m_outofBounds = false;
		bool m_gotshot = false;

		int m_posbounds = 5, m_negbounds = -5;
		float m_speed = 2.0f;
	};
}