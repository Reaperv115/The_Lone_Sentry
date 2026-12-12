#pragma once
#include "Core.h"
#include <string>
#include "OpenGLContext.h"
#include "GraphicsBackend.h"
#include "GameWindowSettings.h"
#include "Camera/Camera.h"
#include "../Buffers/ConstantBuffer.h"
#include "Shaders/Shader.h"
#include "../Entity/Primitives.h"


namespace Graphics
{
	class OpenGLBackend : public GraphicsBackend
	{
	public:
		bool OnInitialize(const Engine::GameWindowSettings& windowsettings) override;
		FrameStatus BeginFrame() override;
		bool EndFrame() override;

		void SetAPIFlags();

		static inline GLFWwindow* GetNativeWindow() { return m_window; }

		bool ShouldWindowClose() const;
	private:
		static GLFWwindow* m_window;
		
		Engine::Unique<Engine::ConstantBuffer> m_trianglecb;
		Engine::Unique<Engine::ConstantBuffer> m_squarecb;
		std::vector<Engine::Unique<Engine::Shader>> m_colorshaders, m_textureshaders, m_backgroundshaders;

		Engine::Unique<Engine::VertexArray> m_trianglevertexarray;
		Engine::Unique<Engine::VertexArray> m_squarevertexarray;

		Primitives::Triangle m_triangle;
		Primitives::Square m_square;


		float m_windowWidth, m_windowHeight;
		std::string m_windowTitle;
		
	};
}