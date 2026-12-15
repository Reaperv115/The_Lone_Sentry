#include "gepch.h"
#include "AmmoCache.h"

static thread_local std::mt19937 rng(std::random_device{}());

Gameplay::AmmoCache::AmmoCache()
{
	
}

Gameplay::AmmoCache::~AmmoCache()
{

}

void Gameplay::AmmoCache::OnInit()
{
	m_transform.m_scalar = 1.0f;
	std::uniform_int_distribution<int> dist(m_negbounds, m_posbounds);


	m_transform.m_position = glm::vec3(m_negbounds, dist(rng), 0.0f);
	std::println("AmmoCache position: ({}, {}, {})", m_transform.m_position.x, m_transform.m_position.y, m_transform.m_position.z);

	m_direction = glm::vec3(1.0f, 0.0f, 0.0f);
}

void Gameplay::AmmoCache::OnUpdate(float dt)
{
	m_transform.m_position += m_direction * dt * m_speed;
	std::println("AmmoCache position: ({}, {}, {})", m_transform.m_position.x, m_transform.m_position.y, m_transform.m_position.z);
	
	if (m_transform.m_position.x > m_posbounds)
		m_outofBounds = true;
}

void Gameplay::AmmoCache::OnRender()
{
	Renderer::RendererFrontend::DrawSquare(m_transform.m_position, m_transform.m_scalar);
}

