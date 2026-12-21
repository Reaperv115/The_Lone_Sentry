#include "gepch.h"
//#include "OpenGLRendererFrontend.h"
//
//bool Renderer::RendererFrontend::OnInitialize()
//{
//	m_instance = this;
//	m_rendererbackend = Engine::CreateUnique<Renderer::OpenGLRendererBackend>();
//	if (!m_rendererbackend->OnInitialize())
//	{
//		std::println("Failed to initialize renderer backend");
//		return false;
//	}
//	return true;
//}
//
//void Renderer::RendererFrontend::DrawPlayerTriangle(const glm::vec3& position, const float rotation, const float scale)
//{
//	m_instance->DrawPlayerTriangleImpl(position, rotation, scale);
//}
//
//void Renderer::RendererFrontend::DrawPlayerTriangleImpl(const glm::vec3& position, const float rotation, const float scale)
//{
//	m_rendererbackend->DrawPlayerTriangle(position, rotation, scale);
//}
//
//void Renderer::RendererFrontend::DrawEnemyTriangle(const glm::vec3& position, const float rotation, const float scale)
//{
//	m_instance->DrawEnemyTriangleImpl(position, rotation, scale);
//}
//
//void Renderer::RendererFrontend::DrawEnemyTriangleImpl(const glm::vec3& position, const float rotation, const float scale)
//{
//	m_rendererbackend->DrawEnemyTriangle(position, rotation, scale);
//}
//
//void Renderer::RendererFrontend::DrawWeaponTriangle(const glm::vec3& position, const float rotation, const float scale)
//{
//	m_instance->DrawWeaponTriangleImpl(position, rotation, scale);
//}
//
//void Renderer::RendererFrontend::DrawWeaponTriangleImpl(const glm::vec3& position, const float rotation, const float scale)
//{
//	m_rendererbackend->DrawWeaponTriangle(position, rotation, scale);
//}
//
//void Renderer::RendererFrontend::DrawSquare(const glm::vec3& position, const float scale)
//{
//	m_instance->DrawSquareImpl(position, scale);
//}
//
//void Renderer::RendererFrontend::DrawSquareImpl(const glm::vec3& position, const float scale)
//{
//	m_rendererbackend->DrawSquare(position, scale);
//}
//
//Renderer::RendererFrontend* Renderer::RendererFrontend::m_instance = nullptr;