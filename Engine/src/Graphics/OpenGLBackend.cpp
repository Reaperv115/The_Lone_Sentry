#include "gepch.h"
#include "OpenGLBackend.h"


bool Graphics::OpenGLBackend::OnInitialize(const Engine::GameWindowSettings& windowsettings)
{


	m_windowWidth = windowsettings.m_width;
	m_windowHeight = windowsettings.m_height;
	m_windowTitle = windowsettings.m_title;

	//m_window = window;
	if (!glfwInit())
	{
		std::println("Failed to initialize GLFW");
		return false;
	}

	m_window = glfwCreateWindow(m_windowWidth, m_windowHeight, m_windowTitle.c_str(), nullptr, NULL);
	if (!m_window)
	{
		std::println("Failed to create window");
		return false;
	}

	if (!Graphics::OpenGLContext::OnInit(m_window))
	{
		std::println("FAILED to create OpenGL context");
		return false;
	}

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::println("Failed to initialize GLAD");
		return false;
	}

	SetAPIFlags();

	Call(glViewport(0, 0, m_windowWidth, m_windowHeight));
	return true;
}

Graphics::FrameStatus Graphics::OpenGLBackend::BeginFrame()
{
	Call(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
	return FrameStatus::Ready;
}

bool Graphics::OpenGLBackend::EndFrame()
{
	glfwSwapBuffers(m_window);
	return true;
}

void Graphics::OpenGLBackend::SetAPIFlags()
{
	Call(glEnable(GL_BLEND));
	Call(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));
	Call(glPolygonMode(GL_FRONT_AND_BACK, GL_FILL));
	Call(glEnable(GL_DEPTH_TEST));
}

bool Graphics::OpenGLBackend::ShouldWindowClose() const
{
	return glfwWindowShouldClose(m_window);
}

GLFWwindow* Graphics::OpenGLBackend::m_window = nullptr;