#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


namespace Renderer
{
	enum ShaderUsage
	{
		color = 0,
		geometry,
		texture
	};

	class GraphicsRendererBackend
	{
	public:
		virtual ~GraphicsRendererBackend() = default;
		virtual bool OnInitialize() = 0;
		virtual void PrepareGeometry() = 0;
		virtual void DrawPlayerTriangle(const glm::vec3& position, const float rotation, const float scale) = 0;
		virtual void DrawEnemyTriangle(const glm::vec3& position, const float rotation, const float scale) = 0;
		virtual void DrawWeaponTriangle(const glm::vec3& position, const float rotation, const float scale) = 0;
		virtual void DrawSquare(const glm::vec3& position, const float rotation, const float scale) = 0;
	};

}