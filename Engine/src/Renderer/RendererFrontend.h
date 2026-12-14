#pragma once
#include <glm/glm.hpp>
#include "GraphicsRendererBackend.h"
#include "OpenGLRendererBackend.h"

namespace Renderer
{
	class RendererFrontend
	{
	public:
		RendererFrontend() = default;
		bool OnInitialize();
		static RendererFrontend* GetInstance() {if (m_instance == nullptr) m_instance = new RendererFrontend(); return m_instance; }
		static void DrawPlayerTriangle(const glm::vec3& position, const float rotation, const float scale);
		void DrawPlayerTriangleImpl(const glm::vec3& position, const float rotation, const float scale);
		static void DrawEnemyTriangle(const glm::vec3& position, const float rotation, const float scale);
		void DrawEnemyTriangleImpl(const glm::vec3& position, const float rotation, const float scale);
		static void DrawWeaponTriangle(const glm::vec3& position, const float rotation, const float scale);
		void DrawWeaponTriangleImpl(const glm::vec3& position, const float rotation, const float scale);
		static void DrawSquare(const glm::vec3& position, const float rotation, const float scale);
		void DrawSquareImpl(const glm::vec3& position, const float rotation, const float scale);
	private:
		Engine::Unique<Renderer::GraphicsRendererBackend> m_rendererbackend;

		static RendererFrontend* m_instance;
	};
}