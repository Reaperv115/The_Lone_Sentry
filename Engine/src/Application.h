#pragma once
#include "Graphics/GraphicsBackend.h"
#include "Graphics/OpenGLBackend.h"
#include "Graphics/VulkanBackend.h"
#include "Renderer/GraphicsRendererBackend.h"
#include "Renderer/OpenGLRendererBackend.h"
#include "../../Game/src/Layers/GameLayer.h"
#include "../../Game/src/Layers/ImGuiLayer.h"
#include "Layers/LayerStack.h"
#include "GameWindow.h"
#include "Events/WindowEvent.h"
#include "Core.h"
#include "Camera/Camera.h"
#include "Graphics/OpenGLContext.h"

namespace Renderer
{
	enum RendererAPI
	{
		OpenGL,
		Vulkan
	};
}

namespace Engine
{
	class Application
	{
	public:
		Application();
		~Application();

		void OnInit(Renderer::RendererAPI api);
		void Run();
		void OnEvent(Event& event);

	private:
		LayerStack m_layerstack;
		bool m_isRunning;

		Unique<Camera> m_camera;
		Unique<Graphics::GraphicsBackend> m_graphicsbackend;
		Unique<Renderer::GraphicsRendererBackend> m_graphicsrendererbackend;
		Unique<Renderer::RendererFrontend> m_rendererfrontend;
		Unique<GameWindow> m_gamewindow;
	};
}

