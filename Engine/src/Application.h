#pragma once
#include "Graphics/Graphics.h"
#include "../../Game/src/Layers/GameLayer.h"
#include "../../Game/src/Layers/ImGuiLayer.h"
#include "Layers/LayerStack.h"
#include "GameWindow.h"
#include "Events/WindowEvent.h"
#include "Core.h"
#include "Renderer/Renderer.h"
#include "Camera/Camera.h"

namespace Engine
{
	class Application
	{
	public:
		Application();
		~Application();

		void OnInit(const GameWindowSettings& settings);
		void Run();
		void OnEvent(Event& event);

		static inline void ClearBuffer()
		{
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		}
	private:
		LayerStack m_layerstack;
		bool m_isRunning;

		Camera m_camera;
		Unique<Graphics> m_graphics;
		Unique<GameWindow> m_gamewindow;
	};
}

