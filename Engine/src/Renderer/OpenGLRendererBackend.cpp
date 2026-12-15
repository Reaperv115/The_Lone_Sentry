#include "gepch.h"
#include "OpenGLRendererBackend.h"

bool Renderer::OpenGLRendererBackend::OnInitialize()
{
	PrepareGeometry();
	if (!LoadShaders(m_shaderpath))
	{
		std::println("something happened with the shaders");
	}

	return true;
}

void Renderer::OpenGLRendererBackend::PrepareGeometry()
{
	m_trianglecb = Engine::CreateUnique<Engine::ConstantBuffer>(sizeof(glm::mat4), 0);
	m_squarecb = Engine::CreateUnique<Engine::ConstantBuffer>(sizeof(glm::mat4), 0);
	m_trianglevertexarray = Engine::CreateUnique<Engine::VertexArray>();
	m_squarevertexarray = Engine::CreateUnique<Engine::VertexArray>();

	// creating triangle primitive
	Primitives::Vertex v1, v2, v3;

	Primitives::Vertex trianglecolorvertices[3] =
	{
		v1 = Primitives::Vertex(-0.25f, -0.25f, 0.0f, 1.0f, 0.0f, 0.0f,  1.0f, 0.0f), // bottom left
		v2 = Primitives::Vertex(0.0f,    0.25f, 0.0f, 0.0f, 1.0f, 0.0f,  0.5f, 0.0f), // top center
		v3 = Primitives::Vertex(0.25f, - 0.25f, 0.0f, 0.0f, 0.0f, 1.0f,  -1.0f, 0.0f)  // bottom right

	};
	m_triangle.CalculateRadius(glm::vec3(v1.x, v1.y, v1.z), glm::vec3(v2.x, v2.y, v2.z), glm::vec3(v3.x, v3.y, v3.z));

	m_triangle.vbl = Engine::CreateUnique<Engine::VertexBufferLayout>();
	m_triangle.vbl->Push<float>(3);
	m_triangle.vbl->Push<float>(3);
	m_triangle.vbl->Push<float>(2);

	unsigned int triangleindices[3] =
	{
		0, 1, 2
	};

	m_triangle.vb = Engine::CreateUnique<Engine::VertexBuffer>(trianglecolorvertices, sizeof(trianglecolorvertices));
	m_trianglevertexarray->AddVertexBuffer(*m_triangle.vb, *m_triangle.vbl);

	m_triangle.ib = Engine::CreateUnique<Engine::IndexBuffer>(triangleindices, std::size(triangleindices));

	// creating square primitive
	Primitives::Vertex sv1, sv2, sv3, sv4;


	Primitives::Vertex squarecolorvertices[4] =
	{
		sv1 = Primitives::Vertex{ -0.25f, -0.25f,  0.0f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f },
		sv2 = Primitives::Vertex{ -0.25f,  0.25f,  0.0f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f },
		sv3 = Primitives::Vertex{ 0.25f,  -0.25f, 0.0f,	  0.0f, 0.0f, 1.0f,  1.0f, 1.0f },
		sv4 = Primitives::Vertex{ 0.25f,  0.25f,  0.0f,	  1.0f, 0.0f, 0.0f,  0.0f, 1.0f }

	};
	m_square.CalculateRadius(glm::vec3(sv1.x, sv1.y, sv1.z), glm::vec3(sv2.x, sv2.y, sv2.z), glm::vec3(sv3.x, sv3.y, sv3.z), glm::vec3(sv4.x, sv4.y, sv4.z));
	m_square.vbl = Engine::CreateUnique<Engine::VertexBufferLayout>();
	m_square.vbl->Push<float>(3);
	m_square.vbl->Push<float>(3);
	m_square.vbl->Push<float>(2);

	unsigned int squareindices[6] =
	{
		0, 1, 2,
		2, 1, 3
	};

	m_square.vb = Engine::CreateUnique<Engine::VertexBuffer>(squarecolorvertices, sizeof(squarecolorvertices));
	m_squarevertexarray->AddVertexBuffer(*m_square.vb, *m_square.vbl);

	m_square.ib = Engine::CreateUnique<Engine::IndexBuffer>(squareindices, 6);
}

void Renderer::OpenGLRendererBackend::DrawPlayerTriangle(const glm::vec3& position, const float rotation, const float scale)
{
	glm::mat4x4 transform = glm::translate(glm::mat4(1.0f), position);
	transform = glm::rotate(transform, rotation, glm::vec3(0.0f, 0.0f, 1.0f));
	transform = glm::scale(transform, glm::vec3(scale, scale, scale));
	transform = Engine::Camera::GetProjectionViewModelMatrix(transform);

	m_trianglecb->SetData(&transform, sizeof(glm::mat4), 0);
	m_trianglecb->Bind();

	auto shader = FindShaderByName("TriangleColor");
	if (!shader)
	{
		std::println("Failed to load triangle color shader");
		return;
	}
	else
	{
		BindUniformBlock(shader->GetID(), "Transform", 0);
		shader->Bind();
	}

	m_trianglevertexarray->Bind();
	m_triangle.vb->Bind();
	m_triangle.ib->Bind();
	Call(glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, nullptr))
}

void Renderer::OpenGLRendererBackend::DrawEnemyTriangle(const glm::vec3& position, const float rotation, const float scale)
{
	glm::mat4x4 transform = glm::translate(glm::mat4(1.0f), position);
	transform = glm::rotate(transform, rotation, glm::vec3(0.0f, 0.0f, 1.0f));
	transform = glm::scale(transform, glm::vec3(scale, scale, scale));
	transform = Engine::Camera::GetProjectionViewModelMatrix(transform);

	m_trianglecb->SetData(&transform, sizeof(glm::mat4), 0);
	m_trianglecb->Bind();

	auto shader = FindShaderByName("EnemyColor");
	if (!shader)
	{
		std::println("Failed to load triangle color shader");
		return;
	}
	else
	{
		BindUniformBlock(shader->GetID(), "Transform", 0);
		shader->Bind();
	}

	m_trianglevertexarray->Bind();
	m_triangle.vb->Bind();
	m_triangle.ib->Bind();
	Call(glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, nullptr))
}

void Renderer::OpenGLRendererBackend::DrawWeaponTriangle(const glm::vec3& position, const float rotation, const float scale)
{
	glm::mat4x4 transform = glm::translate(glm::mat4(1.0f), position);
	transform = glm::rotate(transform, rotation, glm::vec3(0.0f, 0.0f, 1.0f));
	transform = glm::scale(transform, glm::vec3(scale, scale, scale));
	transform = Engine::Camera::GetProjectionViewModelMatrix(transform);

	m_trianglecb->SetData(&transform, sizeof(glm::mat4), 0);
	m_trianglecb->Bind();

	auto shader = FindShaderByName("WeaponColor");
	if (!shader)
	{
		std::println("Failed to load triangle color shader");
		return;
	}
	else
	{
		BindUniformBlock(shader->GetID(), "Transform", 0);
		shader->Bind();
	}

	m_trianglevertexarray->Bind();
	m_triangle.vb->Bind();
	m_triangle.ib->Bind();
	Call(glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, nullptr))
}

void Renderer::OpenGLRendererBackend::DrawSquare(const glm::vec3& position, const float scale)
{
	glm::mat4x4 transform = glm::translate(glm::mat4(1.0f), position);
	transform = glm::scale(transform, glm::vec3(scale, scale, scale));
	transform = Engine::Camera::GetProjectionViewModelMatrix(transform);

	m_squarecb->SetData(&transform, sizeof(glm::mat4), 0);
	m_squarecb->Bind();

	auto shader = FindShaderByName("AmmoCacheColor");
	if (!shader)
	{
		std::println("Failed to load ammo cache color shader");
		return;
	}
	else
	{
		BindUniformBlock(shader->GetID(), "Transform", 0);
		shader->Bind();
	}
	m_squarevertexarray->Bind();
	m_square.vb->Bind();
	m_square.ib->Bind();
	Call(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr))
}

void Renderer::OpenGLRendererBackend::BindUniformBlock(const unsigned int shaderid, const std::string& blockname, const unsigned int bindingslot)
{
	// tells the shader where to find the uniform block in memory, and which binding slot to use for it
	GLuint blockIndex = glGetUniformBlockIndex(shaderid, blockname.c_str());
	if (blockIndex != GL_INVALID_INDEX)
	{
		glUniformBlockBinding(shaderid, blockIndex, bindingslot);
	}
}

bool Renderer::OpenGLRendererBackend::LoadShaders(const std::string& filepath)
{
	namespace fs = std::filesystem;
	std::println("Working directory: {}", fs::current_path().string());
	if (!fs::exists(filepath) || !fs::is_directory(filepath))
	{
		std::println("Invalid directory: {}", filepath);
		return false;
	}

	for (const auto& entry : fs::directory_iterator(filepath))
		if (entry.is_regular_file())
		{
			std::string _filepath = entry.path().string();
			std::string filename = entry.path().filename().string();
			std::string extension = entry.path().extension().string();

			if (extension == ".frag")
			{
				
				std::string shadername = filename.substr(0, filename.find_last_of('.'));
				std::string fragmentpath = filepath + "/" + shadername + ".frag";
				std::string vertexpath = filepath + "/" + shadername + ".vert";

				if (!fs::exists(fragmentpath))
				{
					std::println("Fragment shader not found for: {}", shadername);
					continue;
				}
				if (!fs::exists(vertexpath))
				{
					std::println("Vertex shader not found for: {}", shadername);
					continue;
				}
				else
				{
					auto shader = Engine::CreateUnique<Engine::Shader>(vertexpath, fragmentpath);
					shader->SetName(shadername);
					m_shaders.push_back(std::move(shader));
				}
				
			}
		}

	if (m_shaders.empty())
	{
		std::println("No shaders found in directory: {}", filepath);
		return false;
	}

	return true;
}

Engine::Shader* Renderer::OpenGLRendererBackend::FindShaderByName(const std::string& shadertolookfor)
{
	for (const auto& shader : m_shaders)
	{
		if (shader->GetName() == shadertolookfor)
		{
			m_currentshader = shader.get();
			break;
		}
	}
	return m_currentshader;
}
