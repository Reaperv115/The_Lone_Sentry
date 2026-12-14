#include "gepch.h"
#include "Loadout.h"

namespace Gameplay
{

	Loadout::Loadout()
		: m_numpowerShots(10), m_reloadTime(1.0f), m_normalshotcollisionDetected(false), m_powershotcollisionDetected(false), m_outofbounds(false)
	{
		
	}

	Loadout::~Loadout()
	{

	}

	void Loadout::OnInit()
	{
		for (int i = 0; i < m_maxnumPowershots; ++i)
		{
			m_powershots.push_back(Engine::CreateUnique<Weapon>());
		}
	}

	void Loadout::Reload(int numshots)
	{
		for (int i = 0; i < numshots; ++i)
		{
			m_powershots.push_back(Engine::CreateUnique<Weapon>());
		}
	}

	void Loadout::FullReload()
	{
		int numpowershotsToAdd = m_maxnumPowershots - m_numpowerShots;
		for (int i = 0; i < numpowershotsToAdd; ++i)
		{
			m_powershots.push_back(Engine::CreateUnique<Weapon>());
		}
	}

	void Loadout::ShootPowerShot(glm::vec3& startingpos, glm::vec3& target)
	{
		if (IsEmpty())
		{
			std::println("Out of ammo!");
			return;
		}
		else
		{
			for (auto& missile : m_powershots)
			{
				if (!missile->GetIsActive())
				{
					missile->OnInit(startingpos, target);
					missile->SetIsActive(true);
					--m_numpowerShots;
					std::cout << "Shot fired! Remaining ammo: " << m_numpowerShots << std::endl;
					break;
				}
			}
		}
	}

	void Loadout::ShootNormalShot(glm::vec3& startingpos, glm::vec3& target)
	{
		Engine::Unique<Weapon> normshot = Engine::CreateUnique<Weapon>();
		normshot->OnInit(startingpos, target);
		normshot->SetIsActive(true);
		m_normalshots.push_back(std::move(normshot));
	}

	

	void Loadout::OnUpdate()
	{
		for (auto& powershot : m_powershots)
		{
			if  ((powershot)->GetIsActive())
			{
				if ((powershot)->GetPosition().x < -10.0f || (powershot)->GetPosition().x > 10.0f ||
					(powershot)->GetPosition().y < -10.0f || (powershot)->GetPosition().y > 10.0f)
				{
					m_outofbounds = true;
					break;
				}

				if (m_powershotcollisionDetected || m_outofbounds)
				{
					(powershot)->SetIsActive(false);
					m_powershotcollisionDetected = false;
					m_outofbounds = false;
					break;
				}
			}
		}

		for (auto& normshot : m_normalshots)
		{
			if (normshot->GetIsActive())
			{
				if (normshot->GetPosition().x < -10.0f || normshot->GetPosition().x > 10.0f ||
					normshot->GetPosition().y < -10.0f || normshot->GetPosition().y > 10.0f)
				{
					normshot->SetIsActive(false);
				}
				else if (m_normalshotcollisionDetected)
				{
					normshot->SetIsActive(false);
					m_normalshotcollisionDetected = false;
				}
			}
		}
	}

	void Loadout::OnRender()
	{
		for (auto& powershot : m_powershots)
		{
			if (powershot->GetIsActive())
				powershot->OnRender();
		}

		for (auto& normalshot : m_normalshots)
		{
			if (normalshot->GetIsActive())
				normalshot->OnRender();
		}
		
	}

}