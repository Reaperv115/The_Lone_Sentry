#include "gepch.h"
#include "OpenGLRendererFrontend.h"

bool Renderer::OpenGLRendererFrontend::OnInitialize()
{
	m_instance = this;
	m_rendererbackend = Engine::CreateUnique<Renderer::OpenGLRendererBackend>();
	if (!m_rendererbackend->OnInitialize())
	{
		std::println("Failed to initialize renderer backend");
		return false;
	}
	return true;
}

void Renderer::OpenGLRendererFrontend::DrawPlayerTriangle(const glm::vec3& position, const float rotation, const float scale)
{
	m_rendererbackend->DrawPlayerTriangle(position, rotation, scale);
}
void Renderer::OpenGLRendererFrontend::DrawStaticPlayerTriangle(const glm::vec3& position, const float rotation, const float scale)
{
	m_instance->DrawPlayerTriangle(position, rotation, scale);
}

void Renderer::OpenGLRendererFrontend::DrawEnemyTriangle(const glm::vec3& position, const float rotation, const float scale)
{
	m_rendererbackend->DrawEnemyTriangle(position, rotation, scale);
}
void Renderer::OpenGLRendererFrontend::DrawStaticEnemyTriangle(const glm::vec3& position, const float rotation, const float scale)
{
	m_instance->DrawEnemyTriangle(position, rotation, scale);
}

void Renderer::OpenGLRendererFrontend::DrawWeaponTriangle(const glm::vec3& position, const float rotation, const float scale)
{
	m_rendererbackend->DrawWeaponTriangle(position, rotation, scale);
}
void Renderer::OpenGLRendererFrontend::DrawStaticWeaponTriangle(const glm::vec3& position, const float rotation, const float scale)
{
	m_instance->DrawWeaponTriangle(position, rotation, scale);
}

void Renderer::OpenGLRendererFrontend::DrawSquare(const glm::vec3& position, const float scale)
{
	m_rendererbackend->DrawSquare(position, scale);
}
void Renderer::OpenGLRendererFrontend::DrawStaticSquare(const glm::vec3& position, const float scale)
{
	m_instance->DrawSquare(position, scale);
}
Renderer::OpenGLRendererFrontend* Renderer::OpenGLRendererFrontend::m_instance;