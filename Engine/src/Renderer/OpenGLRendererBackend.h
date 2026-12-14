#pragma once
#include "GraphicsRendererBackend.h"
#include "../Entity/Primitives.h"
#include "../Buffers/ConstantBuffer.h"
#include "../Buffers/VertexArray.h"
#include <string>
#include "../Shaders/Shader.h"
#include "Camera/Camera.h"

namespace Renderer
{
	class OpenGLRendererBackend : public GraphicsRendererBackend
	{
	public:
		bool OnInitialize() override;
		void PrepareGeometry() override;
		void DrawPlayerTriangle(const glm::vec3& position, const float rotation, const float scale) override;
		void DrawEnemyTriangle(const glm::vec3& position, const float rotation, const float scale) override;
		void DrawWeaponTriangle(const glm::vec3& position, const float rotation, const float scale) override;
		void DrawSquare(const glm::vec3& position, const float rotation, const float scale) override;
	private:
		void BindUniformBlock(const unsigned int shaderid, const std::string& blockname, const unsigned int bindingslot = 0);
		bool LoadShaders(const std::string& filepath);
		Engine::Shader* FindShaderByName(const std::string& shadertolookfor);
	private:
		Primitives::Triangle m_triangle;
		Primitives::Square m_square;

		Engine::Unique<Engine::VertexArray> m_trianglevertexarray;
		Engine::Unique<Engine::VertexArray> m_squarevertexarray;

		Engine::Unique<Engine::ConstantBuffer> m_trianglecb;
		Engine::Unique<Engine::ConstantBuffer> m_squarecb;

		std::vector<Engine::Unique<Engine::Shader>> m_shaders;
		Engine::Shader* m_currentshader;

		const std::string m_shaderpath = "src/Shaders";

	};
}