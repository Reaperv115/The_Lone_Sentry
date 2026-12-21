#pragma once
#include "glm/glm.hpp"
#include <glm/gtc/constants.hpp>
#include "Entity/Entity.h"
#include "Entity/Primitives.h"
#include "Renderer/RendererFrontend.h"
#include "Renderer/OpenGLRendererFrontend.h"

namespace Gameplay

{
	class Weapon : public Engine::Entity, public Primitives::Triangle
	{
	public:
		Weapon(const glm::vec3& playerposition, const glm::vec3& target);
		Weapon();
		~Weapon();

		void OnInit(const glm::vec3& playerposition, const glm::vec3& target);

		virtual void OnInit() override;
		virtual void OnUpdate(float dt) override;
		virtual void OnUpdate(GLFWwindow* window, float dt) override {}
		virtual void OnUpdate(const glm::vec3& playerposition, float dt) override {}
		virtual void OnRender() override;


		inline void SetIsActive(bool active) { m_isActive = active; }
		inline bool GetIsActive() const { return m_isActive; }

		glm::vec3& GetPosition() { return m_transform.m_position; }
		Transform::Transform& GetTransform() { return m_transform; }

	private:
		float m_speed;
		bool m_isActive;
		glm::vec3 m_target;
		glm::vec3 m_direction;
		Transform::Transform m_transform;
	};
}