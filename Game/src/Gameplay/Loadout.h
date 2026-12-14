#pragma once
#include "Core.h"
#include <vector>
#include "Weapon.h"
#include <print>
#include <iostream>

namespace Gameplay
{
	class Loadout
	{
	public:
		Loadout();
		~Loadout();

		void Reload(int numshots);
		void FullReload();
		void ShootPowerShot(glm::vec3& startingpos, glm::vec3& target);
		void ShootNormalShot(glm::vec3& startingpos, glm::vec3& target);
		void OnInit();
		void OnUpdate();
		void OnRender();
		bool IsEmpty() const { return m_numpowerShots <= 0; }

		int GetAmmo() const { return m_numpowerShots; }
		inline void NormalShotCollided() { m_normalshotcollisionDetected = true; }
		inline void PowerShotCollided() { m_powershotcollisionDetected = true; }
		std::vector<Engine::Unique<Weapon>>& GetNormalShots() { return m_normalshots; }
		std::vector<Engine::Unique<Weapon>>& GetPowerShots() { return m_powershots; }


	private:

		std::vector<Engine::Unique<Weapon>> m_powershots;
		std::vector<Engine::Unique<Weapon>> m_normalshots;
		
		bool m_outofbounds;
		bool m_normalshotcollisionDetected, m_powershotcollisionDetected;
		int m_numpowerShots, m_maxnumPowershots = 10;
		float m_reloadTime;
	};
}