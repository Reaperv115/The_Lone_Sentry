#include "gepch.h"
#include "GameWindow.h"

Engine::GameWindow::GameWindow()
{
}


void Engine::GameWindow::OnInit()
{

	glfwSetWindowUserPointer(Graphics::OpenGLContext::GetNativeWindow(), &eventcallback);

	glfwSetWindowCloseCallback(Graphics::OpenGLContext::GetNativeWindow(), [](GLFWwindow* window)
		{
			auto& callback = *static_cast<EventCallbackFn*>(glfwGetWindowUserPointer(window));
			WindowCloseEvent event;
			callback(event);
		});
	glfwSetWindowSizeCallback(Graphics::OpenGLContext::GetNativeWindow(), [](GLFWwindow* window, int width, int height)
		{
			auto& callback = *static_cast<EventCallbackFn*>(glfwGetWindowUserPointer(window));
			WindowResizeEvent event(width, height);
			std::println("Window resized to {}x{}", width, height);
			Camera::SetProjectionValues(5.0f, static_cast<float>(width) / static_cast<float>(height));
			callback(event);
		});

}

void Engine::GameWindow::OnUpdate()
{
	Input::OnUpdate();
	glfwPollEvents();
}


