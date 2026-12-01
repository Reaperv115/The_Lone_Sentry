#include "gepch.h"
#include "Application.h"

Engine::Application::Application()
	: m_isRunning(true)
{
	
}

Engine::Application::~Application()
{

}

void Engine::Application::OnInit(const GameWindowSettings& settings)
{
	// Initialize graphics system. Important to do this before creating the game window, 
	// as the game window relies on the graphics system being initialized and validating window handle.
	m_graphics = CreateUnique<Graphics>(settings.width, settings.height, settings.title);
	if (!m_graphics->OnInit())
	{
		std::println("Failed to init graphics");
		return;
	}

	//m_graphics->CreateVulkanInstance();

	// Initialize the game window
	m_gamewindow = CreateUnique<GameWindow>();
	m_gamewindow->OnInit(settings);
	m_gamewindow->SetEventCallback(GE_BIND_EVENT_FN(Engine::Application::OnEvent));

	

	auto gameLayer = CreateUnique<Gameplay::GameLayer>(Graphics::GetNativeWindow());
	Gameplay::GameLayer* gamelayer = gameLayer.get();
	m_layerstack.PushLayer(std::move(gameLayer));

	auto imguiLayer = CreateUnique<Gameplay::ImGuiLayer>(Graphics::GetNativeWindow(), gamelayer->GetLevel());
	m_layerstack.PushLayer(std::move(imguiLayer));

	m_camera = Camera();
	Input::Initialize(Graphics::GetNativeWindow());
	Renderer::OnInit();
	
}

void Engine::Application::Run()
{
	float lasttime = (float)glfwGetTime();

	// Main application loop
	while (m_isRunning && !m_gamewindow->GetGFX()->ShouldWindowClose())
	{
		float currentTime = (float)glfwGetTime();
		float deltatime = currentTime - lasttime;
		lasttime = currentTime;

		ClearBuffer();

		// Update and render layers
		for (auto& layer : m_layerstack)
		{
			layer->OnUpdate(deltatime);
			layer->OnRender();
		}

		// Update the game window
		m_gamewindow->OnUpdate();
	}
}

void Engine::Application::OnEvent(Event& event)
{
	EventDispatcher dispatcher(event);
	dispatcher.Dispatch<WindowCloseEvent>([this](WindowCloseEvent& e)
		{
			m_isRunning = false;
			return true;
		});

	for (auto it = m_layerstack.rbegin(); it != m_layerstack.rend(); ++it)
	{
		if (event.handled)
			break;
		(*it)->OnEvent(event);
	}
}
