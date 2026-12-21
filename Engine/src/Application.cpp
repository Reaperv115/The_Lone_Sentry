#include "gepch.h"
#include "Application.h"

Engine::Application::Application()
	: m_isRunning(true), m_graphicsbackend(nullptr), m_gamewindow(nullptr)
{
	
}

Engine::Application::~Application()
{

}

void Engine::Application::OnInit(Renderer::RendererAPI api)
{
	if (api == Renderer::RendererAPI::Vulkan)
	{
		if (!glfwVulkanSupported())
			std::println("Vulkan not supported");
		else
		{
			m_graphicsbackend = CreateUnique<Graphics::VulkanBackend>();
		}
	}

	else
	{

		m_graphicsbackend = CreateUnique<Graphics::OpenGLBackend>();
		if (!m_graphicsbackend->OnInitialize())
		{
			std::println("Failed to init graphics");
			return;
		}

		m_graphicsrendererbackend = CreateUnique<Renderer::OpenGLRendererBackend>();
		m_graphicsrendererbackend->OnInitialize();

		m_rendererfrontend = CreateUnique<Renderer::OpenGLRendererFrontend>();
		m_rendererfrontend->OnInitialize();

		m_camera = CreateUnique<Camera>();
		m_camera->OnInit();
	}
	
	

	// Initialize the game window
	m_gamewindow = CreateUnique<GameWindow>();
	m_gamewindow->SetEventCallback(GE_BIND_EVENT_FN(Engine::Application::OnEvent));
	m_gamewindow->OnInit();

	

	auto gameLayer = CreateUnique<Gameplay::GameLayer>(Graphics::OpenGLBackend::GetNativeWindow());
	Gameplay::GameLayer* gamelayer = gameLayer.get();
	m_layerstack.PushLayer(std::move(gameLayer));

	auto imguiLayer = CreateUnique<Gameplay::ImGuiLayer>(Graphics::OpenGLBackend::GetNativeWindow(), gamelayer->GetLevel());
	m_layerstack.PushLayer(std::move(imguiLayer));

	
	Input::Initialize(Graphics::OpenGLBackend::GetNativeWindow());
	
}

void Engine::Application::Run()
{
	float lasttime = (float)glfwGetTime();

	// Main application loop
	while (m_isRunning && !m_graphicsbackend->ShouldWindowClose())
	{
		// calculate delta time
		float currentTime = (float)glfwGetTime();
		float deltatime = currentTime - lasttime;
		lasttime = currentTime;

		// update window and input
		m_gamewindow->OnUpdate();

		// clear window and begin new frame
		m_graphicsbackend->BeginFrame();

		// Update and render layers
		for (auto& layer : m_layerstack)
		{
			layer->OnUpdate(deltatime);
			layer->OnRender();
		}

		// Present frame
		m_graphicsbackend->EndFrame();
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
