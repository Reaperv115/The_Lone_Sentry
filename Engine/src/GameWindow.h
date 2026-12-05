#pragma once
#include "Core.h"
#include "Graphics/OpenGLContext.h"
#include <functional>
#include "Events/Event.h"
#include "Events/WindowEvent.h"
#include "Events/KeyEvent.h"
#include "Events/MouseButtonEvent.h"
#include "Input/Input.h"
#include "Camera/Camera.h"


namespace Engine
{
	

	using EventCallbackFn = std::function<void(Event&)>;

	class GameWindow
	{
	public:
		GameWindow();
		virtual ~GameWindow() = default;

		void OnInit();
		void OnUpdate();
		void SetEventCallback(const EventCallbackFn& callback) { eventcallback = callback; }

		

	private:
		EventCallbackFn eventcallback;
		static GLFWwindow* m_window;
	};
}

