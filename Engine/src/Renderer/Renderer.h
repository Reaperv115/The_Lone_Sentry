#pragma once
#include "Primitives.h"
#include "Camera/Camera.h"
#include "Shaders/Shader.h"
#include "ConstantBuffer.h"
#include "Core.h"
#include "Textures/Texture.h"
#include "Entity/Transform.h"

namespace Engine
{
	enum ShaderUsage
	{
		color = 0,
		geometry,
		texture
	};

	class Renderer
	{
	public:
		Renderer();
		~Renderer();

		void PrepareGeometry();
		void BindUniformBlock(const unsigned int shaderid, const std::string& blockname, const unsigned int bindingslot = 0);

		static void OnInit();
		void OnInitImpl();

		// triangle
		void DrawTriangleImpl(const glm::vec3& position, const float rotation, const float scale);
		static void DrawTriangle(const glm::vec3& position, const float rotation, const float scale);

		void DrawWeaponTriangleImpl(const glm::vec3& position, const float rotation, const float scale);
		static void DrawWeaponTriangle(const glm::vec3& position, const float rotation, const float scale);

		// square
		void DrawTextureSquareImpl(const glm::vec3& position, const float rotation, float scale, Shader& shader);
		static void DrawTextureSquare(const glm::vec3& position, const float rotation, const float scale, Shader& shader);

		void DrawSquareImpl(const glm::vec3& position, const float rotation, const float scale);
		static void DrawSquare(const glm::vec3& position, const float rotation, const float scale);

		void DrawBackgroundSquareImpl(Shader& shader, Texture& texture, ConstantBuffer& constantbuffer);
		static void DrawBackgroundSquare(Shader& shader, Texture& texture, ConstantBuffer& constantbuffer);

	private:
		static Unique<Renderer> instance;
		Unique<VertexArray> m_colorvertexarray, m_texturevertexarray;;
		Primitives::Triangle triangle;
		Primitives::Square square;
		Unique<ConstantBuffer> triangleCB;
		Unique<ConstantBuffer> squareCB;
	};
}

