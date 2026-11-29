#pragma once

namespace Engine
{
	struct WindowProperties
	{
		const std::string m_windowtitle = "Game Engine";
		const float m_width = 1920.0f;
		const float m_height = 1080.0f;
	};

	class GameWindow
	{
	public:
		GameWindow();
		~GameWindow();
		void OnInit();
		void OnUpdate(float dt);

		GLFWwindow* GetNativeWindow() const { return m_window; }

	private:
		static GLFWwindow* m_window;
	};
}