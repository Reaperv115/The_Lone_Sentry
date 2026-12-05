#pragma once
#include "Graphics/GraphicsBackend.h"
#include "Graphics/OpenGLBackend.h"
#include "Graphics/VulkanBackend.h"
#include "../../Game/src/Layers/GameLayer.h"
#include "../../Game/src/Layers/ImGuiLayer.h"
#include "Layers/LayerStack.h"
#include "GameWindow.h"
#include "Events/WindowEvent.h"
#include "Core.h"
#include "Renderer/Renderer.h"
#include "Camera/Camera.h"
#include "Graphics/OpenGLContext.h"

namespace Engine
{
	class Application
	{
	public:
		Application();
		~Application();

		void OnInit(const Engine::GameWindowSettings& settings);
		void Run();
		void OnEvent(Event& event);

	private:
		LayerStack m_layerstack;
		bool m_isRunning;

		Camera m_camera;
		Unique<Graphics::GraphicsBackend> m_graphicsbackend;
		Unique<GameWindow> m_gamewindow;
		Graphics::RendererAPI api;
	};
}

