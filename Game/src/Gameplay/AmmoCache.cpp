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
	std::println("Initializing AmmoCache");
	m_transform.m_scalar = 1.0f;
	std::uniform_int_distribution<int> dist(Engine::GameWindowSettings::GetBottom(), Engine::GameWindowSettings::GetTop());

	m_transform.m_position = glm::vec3(Engine::GameWindowSettings::GetLeft(), dist(rng), 0.0f);
	

	m_direction = glm::vec3(1.0f, 0.0f, 0.0f);
}

void Gameplay::AmmoCache::OnUpdate(float dt)
{
	m_transform.m_position += m_direction * m_speed * dt;
	
	if (m_transform.m_position.x > Engine::GameWindowSettings::GetRight())
		m_outofBounds = true;
}

void Gameplay::AmmoCache::Reset()
{
	std::uniform_int_distribution<int> dist(Engine::GameWindowSettings::GetLeft(), Engine::GameWindowSettings::GetRight());
	m_transform.m_position = glm::vec3(Engine::GameWindowSettings::GetLeft(), dist(rng), 0.0f);
}

void Gameplay::AmmoCache::OnRender()
{
	Renderer::OpenGLRendererFrontend::DrawStaticSquare(m_transform.m_position, m_transform.m_scalar);
}

