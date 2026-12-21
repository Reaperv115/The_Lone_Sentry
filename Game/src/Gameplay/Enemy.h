#pragma once
#include "Entity/Entity.h"
#include "glm/glm.hpp"
#include "Core.h"
#include <random>
#include "glm/gtc/constants.hpp"
#include"Entity/Primitives.h"
#include "Renderer/RendererFrontend.h"
#include "Renderer/OpenGLRendererFrontend.h"
#include "GameWindowSettings.h"

namespace Gameplay
{
	class Enemy : public Engine::Entity, public Primitives::Triangle
	{
	public:
		Enemy();
		~Enemy();

		void OnInit() override;
		void OnInit(const glm::vec3& target);
		void OnUpdate(float dt) override;
		void OnUpdate(const glm::vec3& playerposition, float dt) override;
		void OnRender() override;

		Transform::Transform& GetTransform() { return m_transform; }
		glm::vec3& GetPosition() { return m_transform.m_position; }
	private:
		float m_speed = 3.0f;
		glm::vec3 m_target;
		float m_orbitradius;
		float m_orbitangle;
	};
}