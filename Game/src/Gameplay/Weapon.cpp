#include "gepch.h"
#include "Weapon.h"

Gameplay::Weapon::Weapon(const glm::vec3& playerposition, const glm::vec3& target)
	: m_speed(15.0f), m_target(0.0f, 0.0f, 0.0f), m_direction(0.0f, 0.0f, 0.0f),
	m_transform(Transform::Transform())
{

}

Gameplay::Weapon::Weapon()
	:m_speed(5.0f), m_target(0.0f, 0.0f, 0.0f), m_direction(0.0f, 0.0f, 0.0f),
	m_isActive(false),
	m_transform(Transform::Transform())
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

	m_direction = m_target - m_transform.m_position;
	m_direction = glm::normalize(m_direction);
	m_transform.m_rotationAngle = -atan2f(m_direction.y, m_direction.x) + glm::half_pi<float>();
}

void Gameplay::Weapon::OnUpdate(float dt)
{
	//std::cout << "direction: " << direction.x << ", " << direction.y << std::endl;
	m_transform.m_position += m_direction * dt * m_speed;
}

void Gameplay::Weapon::OnRender()
{
	Engine::Renderer::DrawWeaponTriangle(m_transform.m_position, m_transform.m_rotationAngle, m_transform.m_scalar);
}
