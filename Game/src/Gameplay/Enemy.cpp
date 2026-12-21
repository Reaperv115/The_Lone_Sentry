#include "gepch.h"
#include "Enemy.h"

static thread_local std::mt19937 rng([] {
	std::seed_seq ss{
		std::random_device{}(),
		std::random_device{}(),
		std::random_device{}()
	};
	return std::mt19937(ss);
}());

Gameplay::Enemy::Enemy()
	: m_target(0.0f, 0.0f, 0.0f)
{
}


Gameplay::Enemy::~Enemy()
{

}

void Gameplay::Enemy::OnInit()
{
	int posbounds = 6, negbounds = -6;
	m_transform.m_scalar = 1.0f;
	std::uniform_int_distribution<int> dist(Engine::GameWindowSettings::GetLeft(), Engine::GameWindowSettings::GetRight());
	int x = dist(rng);
	int y;
	if (x == negbounds || x == posbounds)
	{
		y = dist(rng);
	}
	else
	{
		std::uniform_int_distribution<int> dist2(Engine::GameWindowSettings::GetBottom(), Engine::GameWindowSettings::GetTop());
		y = dist2(rng);
	}
	m_transform.m_position = glm::vec3(x, y, 0);
	float dx = m_transform.m_position.x - m_target.x;
	float dy = m_transform.m_position.y - m_target.y;

	m_transform.m_rotationAngle = atan2f(dy, dx) + glm::half_pi<float>();
}

void Gameplay::Enemy::OnInit(const glm::vec3& target)
{
	m_orbitradius = 6.0f;

	std::uniform_real_distribution<float> dist(0.0f, glm::two_pi<float>());
	m_orbitangle = dist(rng);

	m_transform.m_position.x = target.x + m_orbitradius * cos(m_orbitangle);
	m_transform.m_position.y = target.y + m_orbitradius * sin(m_orbitangle);

	float dx = target.x - m_transform.m_position.x;
	float dy = target.y - m_transform.m_position.y;

	m_transform.m_rotationAngle = atan2f(dy, dx) - glm::half_pi<float>();
}

void Gameplay::Enemy::OnUpdate(const glm::vec3& playerposition, float dt)
{
	glm::vec3 direction = glm::normalize(playerposition - m_transform.m_position);

	m_transform.m_rotationAngle = atan2f(direction.y, direction.x) - glm::half_pi<float>();

	m_transform.m_position += m_speed * direction * dt;
}

void Gameplay::Enemy::OnUpdate(float dt)
{

}

void Gameplay::Enemy::OnRender()
{
	Renderer::OpenGLRendererFrontend::DrawStaticEnemyTriangle(m_transform.m_position, m_transform.m_rotationAngle, m_transform.m_scalar);
}
