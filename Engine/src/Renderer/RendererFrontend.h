#pragma once
#include <glm/glm.hpp>

namespace Renderer
{
	class RendererFrontend
	{
	public:
		virtual bool OnInitialize() = 0;
		virtual void DrawPlayerTriangle(const glm::vec3& position, const float rotation, const float scale) = 0;
		virtual void DrawEnemyTriangle(const glm::vec3& position, const float rotation, const float scale) = 0;
		virtual void DrawWeaponTriangle(const glm::vec3& position, const float rotation, const float scale) = 0;
		virtual void DrawSquare(const glm::vec3& position, const float scale) = 0;

	};
}