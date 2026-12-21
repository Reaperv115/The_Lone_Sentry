#pragma once
#include "vendor/glm/glm.hpp"
#include "../Gameplay/Player.h"
#include "../Gameplay/AmmoCache.h"
#include "Collision/CollisionDetection.h"
#include "../Gameplay/Enemy.h"
#include "../Gameplay/Loadout.h"
#include "../Gameplay/GameManager.h"
#include "Background/Background.h"

struct GLFWwindow;

namespace Gameplay
{

	class Level
	{
	public:
		Level();
		~Level();

		void OnInit(GLFWwindow* window);
		void OnUpdate(float dt);
		void OnRender();

		Player& GetPlayer() { return m_player; }

		void TestDegreeSampling();

	private:
		GLFWwindow* m_window;
		Player m_player;
		Loadout m_loadout;
		Engine::Unique<AmmoCache> m_ammocache = nullptr;
		std::vector<Engine::Unique<Enemy>> m_enemies;
		Engine::Background m_background;

		float m_enemyspawnTimer, m_enemyspawntimerMax = 3.5f;
		float m_ammocacheTimer, m_ammocachetimerMax = 10.0f;
	};
}

