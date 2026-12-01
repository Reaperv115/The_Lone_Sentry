#pragma once

struct GLFWwindow;

namespace Engine
{
	class OpenGLContext
	{
	public:
		OpenGLContext() = default;

		static bool OnInit(GLFWwindow* m_windowhandle);
		static void SwapBuffers();
		static inline GLFWwindow* GetNativeWindow() { return m_windowhandle; }

		
	private:
		static GLFWwindow* m_windowhandle;
	};
}

