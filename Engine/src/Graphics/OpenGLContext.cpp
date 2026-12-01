#include "gepch.h"
#include "OpenGLContext.h"


bool Engine::OpenGLContext::OnInit(GLFWwindow* m_windowhandle)
{
	if (!m_windowhandle)
	{
		std::println("Window handle is null");
		return false;
	}

	OpenGLContext::m_windowhandle = m_windowhandle;
	glfwMakeContextCurrent(m_windowhandle);

	if (glfwGetCurrentContext() != m_windowhandle)
	{
		std::println("Failed to make context current");
		return false;
	}
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::println("Failed to load glad");
		return false;
	}
	glfwSwapInterval(1);
	return true;
}

void Engine::OpenGLContext::SwapBuffers()
{
	glfwSwapBuffers(m_windowhandle);
}

GLFWwindow* Engine::OpenGLContext::m_windowhandle = nullptr;