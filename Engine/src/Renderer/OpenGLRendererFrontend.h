#pragma once
#include "RendererFrontend.h"
#include "Core.h"
#include "OpenGLRendererBackend.h"

namespace Renderer
{
	class OpenGLRendererFrontend : public RendererFrontend
	{
	public:
		bool OnInitialize() override;
		void DrawPlayerTriangle(const glm::vec3& position, const float rotation, const float scale) override;
		static void DrawStaticPlayerTriangle(const glm::vec3& position, const float rotation, const float scale);

		void DrawEnemyTriangle(const glm::vec3& position, const float rotation, const float scale) override;
		static void DrawStaticEnemyTriangle(const glm::vec3& position, const float rotation, const float scale);

		void DrawWeaponTriangle(const glm::vec3& position, const float rotation, const float scale) override;
		static void DrawStaticWeaponTriangle(const glm::vec3& position, const float rotation, const float scale);

		void DrawSquare(const glm::vec3& position, const float scale) override;
		static void DrawStaticSquare(const glm::vec3& position, const float scale);
	private:
		Engine::Unique<OpenGLRendererBackend> m_rendererbackend;
		static OpenGLRendererFrontend* m_instance;
	};
}