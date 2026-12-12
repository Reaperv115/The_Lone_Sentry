#pragma once
#include "Entity/Entity.h"
#include "Input/Input.h"
#include "Utils/Utilities.h"
#include "glm/gtc/constants.hpp"
#include "Loadout.h"
#include "Entity/Primitives.h"
#include "Renderer/RendererFrontend.h"


struct GLFWwindow;

namespace Gameplay
{
	class Player : public Engine::Entity, public Primitives::Triangle
	{
	public:
		Player();
		~Player();

		void OnInit() override;
		void OnUpdate(float dt) override;
		void OnUpdate(GLFWwindow* window, float dt) override;
		void OnRender() override;

		inline bool IsShotLoaded() const { return shotLoaded; }
		const inline Transform::Transform& GetTransform() const { return m_transform; }
		const inline glm::vec3& GetPosition() const { return m_transform.m_position; }
		const inline Loadout& GetLoadout() const { return loadout; }
		inline Loadout& GetLoadout() { return loadout; }


	private:
		Loadout loadout;

		float m_speed;

		const glm::vec3 m_defaultupvector = glm::vec3(0.0f, 1.0f, 0.0f);
		const glm::vec3 m_defaultdownvector = glm::vec3(0.0f, -1.0f, 0.0f);
		const glm::vec3 m_defaultleftvector = glm::vec3(-1.0f, 0.0f, 0.0f);
		const glm::vec3 m_defaultrightvector = glm::vec3(1.0f, 0.0f, 0.0f);

		float radius;
		bool shotLoaded = true;
	};
}

