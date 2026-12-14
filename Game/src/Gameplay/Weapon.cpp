#include "gepch.h"
#include "Weapon.h"

Gameplay::Weapon::Weapon(const glm::vec3& playerposition, const glm::vec3& target)
	: m_speed(15.0f), m_target(0.0f, 0.0f, 0.0f), m_direction(0.0f, 0.0f, 0.0f)
{

}

Gameplay::Weapon::Weapon()
	:m_speed(5.0f), m_target(0.0f, 0.0f, 0.0f), m_direction(0.0f, 0.0f, 0.0f),
	m_isActive(false)
{
	m_transform.m_scalar = 0.35f;

}

Gameplay::Weapon::~Weapon()
{

}

void Gameplay::Weapon::OnInit(const glm::vec3& position, const glm::vec3& target)
{
	m_transform.m_position = position;
	m_target = target;

	m_direction = glm::normalize(m_target - m_transform.m_position);
	m_transform.m_rotationAngle = atan2f(m_direction.y, m_direction.x);
}

void Gameplay::Weapon::OnInit()
{

}

void Gameplay::Weapon::OnUpdate(float dt)
{
	std::cout << "direction: " << m_direction.x << ", " << m_direction.y << std::endl;
	m_direction = glm::normalize(m_direction);
	m_transform.m_position += m_direction * dt * m_speed;
	//m_transform.m_position = glm::normalize(m_transform.m_position);
}

void Gameplay::Weapon::OnRender()
{
	Renderer::RendererFrontend::DrawWeaponTriangle(m_transform.m_position, m_transform.m_rotationAngle, m_transform.m_scalar);
}
