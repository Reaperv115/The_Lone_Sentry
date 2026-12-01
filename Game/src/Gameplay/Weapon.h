#pragma once
#include "glm/glm.hpp"
#include <glm/gtc/constants.hpp>
#include "Renderer/Renderer.h"
#include "Textures/Texture.h"
#include "Entity/Entity.h"
#include "Renderer/Primitives.h"

namespace Gameplay

{
	class Weapon : public Primitives::Triangle
	{
	public:
		Weapon(const glm::vec3& playerposition, const glm::vec3& target);
		Weapon();
		~Weapon();

		void OnInit(const glm::vec3& playerposition, const glm::vec3& target);
		void OnUpdate(float dt);
		void OnRender();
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