#pragma once

struct GLFWwindow;

namespace Graphics
{
	class OpenGLContext
	{
	public:
		OpenGLContext() = default;

		static bool OnInit(GLFWwindow* windowhandle);
		static GLFWwindow* GetNativeWindow() { return m_window; }

	private:
		static GLFWwindow* m_window;

	};
}

