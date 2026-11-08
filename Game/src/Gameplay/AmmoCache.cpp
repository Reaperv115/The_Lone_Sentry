#include "gepch.h"
#include "AmmoCache.h"

static thread_local std::mt19937 rng(std::random_device{}());

Gameplay::AmmoCache::AmmoCache()
	: transform(Transform::Transform())
{
	OnInit();
	//std::cout << "Ammo Cache spawned at: " << this->transform.position.x << ", " << this->transform.position.y << std::endl;
}

Gameplay::AmmoCache::~AmmoCache()
{

}

void Gameplay::AmmoCache::OnInit()
{
	transform.m_scalar = 1.0f;
	std::uniform_int_distribution<int> dist(negbounds, posbounds);


	transform.m_position = glm::vec3(negbounds, dist(rng), 0.0f);

	direction = glm::vec3(1.0f, 0.0f, 0.0f);
}

void Gameplay::AmmoCache::OnUpdate(float dt)
{
	transform.m_position += direction * dt * speed;
	
	if (transform.m_position.x > posbounds)
		outofBounds = true;
}

void Gameplay::AmmoCache::OnRender()
{
	Engine::Renderer::DrawSquare(transform.m_position, 0.0f, transform.m_scalar);
}

