#include "gepch.h"
#include "RendererFrontend.h"

bool Renderer::RendererFrontend::OnInitialize()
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

void Renderer::RendererFrontend::DrawTriangle(const glm::vec3& position, const float rotation, const float scale)
{
	m_instance->DrawTriangleImpl(position, rotation, scale);
}

void Renderer::RendererFrontend::DrawTriangleImpl(const glm::vec3& position, const float rotation, const float scale)
{
	m_rendererbackend->DrawTriangle(position, rotation, scale);
}

void Renderer::RendererFrontend::DrawSquare(const glm::vec3& position, const float rotation, const float scale)
{

}

void Renderer::RendererFrontend::DrawSquareImpl(const glm::vec3& position, const float rotation, const float scale)
{

}

Renderer::RendererFrontend* Renderer::RendererFrontend::m_instance = nullptr;