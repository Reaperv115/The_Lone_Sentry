#pragma once
#include <string>
#include "Textures/Texture.h"
#include "Renderer/VertexBuffer.h"
#include "Renderer/VertexArray.h"
#include "Renderer/IndexBuffer.h"
#include "Renderer/Primitives.h"
#include "Renderer/VertexBufferLayout.h"
#include "Renderer/ConstantBuffer.h"
#include "Shaders/Shader.h"
#include "Renderer/Renderer.h"

namespace Engine
{
	class Background
	{
	public:
		Background();
		~Background();

		bool OnInit(const std::string& filepath);
		void OnUpdate(float dt);
		void OnRender();

		void BindUniformBlock(const unsigned int shaderid, const std::string& blockname, const unsigned int bindingslot = 0);	
	private:
		Unique<VertexBuffer> m_vertexbuffer;
		Unique<VertexBufferLayout> m_vertexbufferlayout;
		Unique<IndexBuffer> m_indexbuffer;
		Unique<Texture> m_texture;
		Unique<Shader> m_shader;
		Unique<ConstantBuffer> m_constantbuffer;
		Unique<VertexArray> m_vertexarray;

		glm::mat4 m_worldmatrix = glm::mat4(1.0f);

		Primitives::Vertex backgroundvertices[4];
		unsigned int backgroundindices[6] = { 0, 1, 2, 2, 1, 3 };
	};

	

}