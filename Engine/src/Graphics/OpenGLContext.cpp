#include "gepch.h"
#include "OpenGLContext.h"


bool Graphics::OpenGLContext::OnInit(GLFWwindow* windowhandle)
{
	if (!windowhandle)
	{
		std::println("Window handle is null");
		return false;
	}
	else
		m_window = windowhandle;

	glfwMakeContextCurrent(m_window);

	if (glfwGetCurrentContext() != m_window)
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

GLFWwindow* Graphics::OpenGLContext::m_window;