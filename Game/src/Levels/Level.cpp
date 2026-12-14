#include "gepch.h"
#include "Level.h"

static thread_local std::mt19937 rng([] {
	std::seed_seq ss{
		std::random_device{}(),
		std::random_device{}(),
		std::random_device{}()
	};
	return std::mt19937(ss);
	}());

Gameplay::Level::Level()
	: m_enemyspawnTimer(m_enemyspawntimerMax), m_ammocacheTimer(3.0f)
{

}

Gameplay::Level::~Level()
{

}

void Gameplay::Level::OnInit(GLFWwindow* window)
{
	this->m_window = window;
	if (!m_background.OnInit("src/Assets/Textures/arcade_shooter_background.jpg"))
	{
		std::println("Failed to load background texture");
	}

	m_player.OnInit();
	m_player.GetLoadout().OnInit();

	auto enemy = Engine::CreateUnique<Enemy>();
	enemy->OnInit(m_player.GetPosition());
	m_enemies.push_back(std::move(enemy));

	m_ammoCache = Engine::CreateUnique<AmmoCache>();

	//TestDegreeSampling();
}

void Gameplay::Level::OnUpdate(float dt)
{
	m_player.OnUpdate(m_window, dt);
	for (auto& enemy : m_enemies)
		enemy->OnUpdate(m_player.GetPosition(), dt);

	for (auto& powershot : m_player.GetLoadout().GetPowerShots())
		if (powershot->GetIsActive())
			powershot->OnUpdate(dt);

	for (auto& normalshot : m_player.GetLoadout().GetNormalShots())
		if (normalshot->GetIsActive())
			normalshot->OnUpdate(dt);

	if (m_ammoCache)
		m_ammoCache->OnUpdate(dt);


	if (m_enemyspawnTimer <= 0.0f)
	{
		auto enemy = Engine::CreateUnique<Enemy>();
		enemy->OnInit(m_player.GetPosition());
		m_enemies.push_back(std::move(enemy));
		m_enemyspawnTimer = m_enemyspawntimerMax;
	}
	else
	{
		m_enemyspawnTimer -= dt;
	}

	/*if (m_ammocacheTimer <= 0.0f)
	{
		if (!m_ammoCache)
		{
			m_ammoCache = Engine::CreateUnique<AmmoCache>();
		}
		else if (!m_ammoCache->IsOutofBounds())
		{
			if (m_ammoCache->IsOutofBounds())
			{
				std::cout << m_ammocacheTimer << std::endl;
				m_ammocacheTimer -= dt;
				if (m_ammocacheTimer <= 0.0f)
				{
					m_ammoCache = Engine::CreateUnique<AmmoCache>();
					m_ammocacheTimer = m_ammocachetimerMax;
				}
			}
		}
	}*/

	// check for collisions between player and enemies
	for (auto it = m_enemies.begin(); it != m_enemies.end();)
	{
		float playerradius = m_player.GetRadius() * m_player.GetTransform().m_scalar;
		float enemyradius = (*it)->GetRadius() * (*it)->GetTransform().m_scalar;
		if (Engine::CollisionDetection::CheckCollision(
			m_player.GetPosition(),
			(*it)->GetPosition(),
			playerradius,
			enemyradius))
		{
			std::println("player hit");
			it = m_enemies.erase(it);
		}
		else
			++it;

	}

	// check for collisions between powershot and enemy
	for (auto& powershot : m_player.GetLoadout().GetPowerShots())
	{
		if (!powershot->GetIsActive())
			continue;
		else
		{
			for (auto enemyIt = m_enemies.begin(); enemyIt != m_enemies.end();)
			{
				float powershotradius = powershot->GetRadius() * powershot->GetTransform().m_scalar;
				float enemyradius = (*enemyIt)->GetRadius() * (*enemyIt)->GetTransform().m_scalar;
				if (Engine::CollisionDetection::CheckCollision(
					powershot->GetPosition(),
					(*enemyIt)->GetPosition(),
					powershotradius,
					enemyradius))
				{
					std::println("enemy hit");
					powershot->SetIsActive(false);
					enemyIt = m_enemies.erase(enemyIt);
				}
				else
					++enemyIt;
			}
		}
	}

	for (auto& powershot : m_player.GetLoadout().GetPowerShots())
	{
		if (powershot->GetIsActive() && m_ammoCache)
		{
			if (!m_ammoCache->IsOutofBounds())
			{
				float weaponradius = powershot->GetRadius() * powershot->GetTransform().m_scalar;
				float ammocacheradius = m_ammoCache->GetRadius() * m_ammoCache->GetTransform().m_scalar;
				if (Engine::CollisionDetection::CheckCollision(powershot->GetPosition(),
					m_ammoCache->GetPosition(),
					weaponradius,
					ammocacheradius))
				{
					std::println("ammo cache hit");
					m_ammoCache = nullptr;
				}
			}

		}
	}


	// normal shot collision with enemies
	/*for (auto enemyit = m_enemies.begin(); enemyit != m_enemies.end();)
	{
		bool erased = false;
		for (auto weaponit = m_player.GetLoadout().GetNormalShots().begin(); weaponit != m_player.GetLoadout().GetNormalShots().end(); ++weaponit)
		{
			if ((*weaponit)->GetIsActive())
			{
				float weaponradius = (*weaponit)->GetRadius() * (*weaponit)->GetTransform().m_scalar;
				float enemyradius = (*enemyit)->GetRadius() * (*enemyit)->GetTransform().m_scalar;
				if (Engine::CollisionDetection::CheckCollision(
					(*weaponit)->GetPosition(),
					(*enemyit)->GetPosition(),
					weaponradius,
					enemyradius))
				{
					std::println("enemy hit");
					player.GetLoadout().NormalShotCollided();
					enemyit = enemies.erase(enemyit);
					erased = true;
					GameManager::GetInstance().IncrementScore();
					break;
				}
			}
		}
		if (!erased)
			++enemyit;
	}*/


	// normal shot collision with ammo cache
	for (auto weaponit = m_player.GetLoadout().GetNormalShots().begin(); weaponit != m_player.GetLoadout().GetNormalShots().end(); ++weaponit)
	{
		if ((*weaponit)->GetIsActive() && m_ammoCache)
		{
			if (!m_ammoCache->IsOutofBounds())
			{
				float weaponradius = (*weaponit)->GetRadius() * (*weaponit)->GetTransform().m_scalar;
				float ammocacheradius = m_ammoCache->GetRadius() * m_ammoCache->GetTransform().m_scalar;
				if (Engine::CollisionDetection::CheckCollision((*weaponit)->GetPosition(),
					m_ammoCache->GetPosition(),
					weaponradius,
					ammocacheradius))
				{
					std::println("ammo cache hit");
					m_ammoCache = nullptr;
				}
			}

		}
	}

	m_player.GetLoadout().OnUpdate();

}

void Gameplay::Level::OnRender()
{
	m_player.OnRender();
	for (auto& enemy : m_enemies)
		enemy->OnRender();

	m_background.OnRender();
	for (auto& normalshot : m_player.GetLoadout().GetNormalShots())
		if (normalshot->GetIsActive())
			normalshot->OnRender();
	for (auto& powerrshot : m_player.GetLoadout().GetPowerShots())
		if (powerrshot->GetIsActive())
			powerrshot->OnRender();
	/*if (m_ammoCache)
		m_ammoCache->OnRender();
	*/
}

void Gameplay::Level::TestDegreeSampling()
{
	std::map<int, int> histogram;
	std::uniform_real_distribution<float> dist(0.0f, glm::two_pi<float>());
	for (int i = 0; i < 10000; ++i)
	{
		float angle = dist(rng);
		int degree = static_cast<int>(glm::degrees(angle));
		histogram[degree]++;
	}
	for (auto& p : histogram)
	{
		std::println("Degree: {}, Count: {}", p.first, p.second);
	}
}
