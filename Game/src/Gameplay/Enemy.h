#pragma once
#include "Entity/Entity.h"
#include "glm/glm.hpp"
#include "Core.h"
#include <random>
#include "glm/gtc/constants.hpp"
#include "Renderer/Renderer.h"
#include"Renderer/Primitives.h"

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
		void OnRender() override;

		Transform::Transform& GetTransform() { return m_transform; }
		glm::vec3& GetPosition() { return m_transform.m_position; }
	private:
		float m_speed = 0.5f;
		glm::vec3 m_target;
		float m_orbitradius;
		float m_orbitangle;
		Transform::Transform m_transform;
	};
}