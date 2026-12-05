#pragma once
#include "Core.h"
#include <string>
#include "OpenGLContext.h"
#include "GraphicsBackend.h"
#include "GameWindowSettings.h"


namespace Graphics
{
	class OpenGLBackend : public GraphicsBackend
	{
	public:
		bool Initialize(const Engine::GameWindowSettings& windowsettings) override;
		FrameStatus BeginFrame() override;
		virtual bool EndFrame() override;

		void SetAPIFlags();

		static inline GLFWwindow* GetNativeWindow() { return m_window; }

		bool ShouldWindowClose() const;
	private:
		static GLFWwindow* m_window;

		float m_windowWidth, m_windowHeight;
		std::string m_windowTitle;

	};
}