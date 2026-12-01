#include "gepch.h"
#include "Background.h"

Engine::Background::Background()
{
	
}

Engine::Background::~Background()
{

}

bool Engine::Background::OnInit(const std::string& filepath)
{
	Primitives::Vertex v1, v2, v3, v4;
	Primitives::Vertex backgroundvertices[4] = 
	{
		v1 = Primitives::Vertex(-1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f),
		v2 = Primitives::Vertex(1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f),
		v3 = Primitives::Vertex(-1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f),
		v4 = Primitives::Vertex(1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f)
	};
	const unsigned int backgroundindices[6] = { 0, 1, 2, 2, 1, 3 };
	m_vertexbuffer = CreateUnique<VertexBuffer>(backgroundvertices, 4 * sizeof(Primitives::Vertex));
	m_indexbuffer = CreateUnique<IndexBuffer>(backgroundindices, 6);

	m_vertexbufferlayout = CreateUnique<VertexBufferLayout>();
	m_vertexbufferlayout->Push<float>(3);
	m_vertexbufferlayout->Push<float>(3);
	m_vertexbufferlayout->Push<float>(2);

	m_vertexarray = CreateUnique<VertexArray>();
	m_vertexarray->Bind();
	m_vertexarray->AddVertexBuffer(*m_vertexbuffer, *m_vertexbufferlayout);
	m_vertexarray->AddIndexBuffer(*m_indexbuffer);

	m_texture = CreateUnique<Texture>(filepath);
	if (!m_texture->OnInit())
	{
		std::println("FAILED to load background texture");
		return false;
	}

	m_constantbuffer = CreateUnique<ConstantBuffer>(sizeof(glm::mat4), 0);
	//m_constantbuffer.SetData(&m_worldmatrix, sizeof(glm::mat4));

	m_shader = CreateUnique<Shader>("src/Shaders/BackgroundTexture.vert", "src/Shaders/BackgroundTexture.frag");
	BindUniformBlock(m_shader->GetID(), "Transform");

	return true;
}

void Engine::Background::OnUpdate(float dt)
{
}

void Engine::Background::OnRender()
{
	Renderer::DrawBackgroundSquare(*m_shader, *m_texture, *m_constantbuffer);
}

void Engine::Background::BindUniformBlock(const unsigned int shaderid, const std::string& blockname, const unsigned int bindingslot)
{
	GLuint blockIndex = glGetUniformBlockIndex(shaderid, blockname.c_str());
	glUniformBlockBinding(shaderid, blockIndex, bindingslot);
}
