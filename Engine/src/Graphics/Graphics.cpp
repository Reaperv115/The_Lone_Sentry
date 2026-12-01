#include "gepch.h"
#include "Graphics.h"

Engine::Graphics::Graphics(float width, float height, const std::string& windowname)
	: m_windowWidth(width), m_windowHeight(height), m_windowTitle(windowname)
{

}

bool Engine::Graphics::OnInit()
{
	if (!glfwInit())
	{
		std::println("Failed to initialize GLFW");
		return false;
	}
	if (!glfwVulkanSupported())
	{
		std::println("Vulkan not supported");
		return false;
	}

	m_window = glfwCreateWindow(m_windowWidth, m_windowHeight, m_windowTitle.c_str(), nullptr, NULL);
	if (!m_window)
	{
		std::println("Failed to create window");
		return false;
	}

	if (!OpenGLContext::OnInit(Graphics::GetNativeWindow()))
	{
		std::println("Failed to init OpenGL context");
		return false;
	}

	Call(glViewport(0, 0, m_windowWidth, m_windowHeight));


	SetAPIFlags();
	return true;
}

void Engine::Graphics::SetAPIFlags()
{
	Call(glEnable(GL_BLEND));
	Call(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));
	Call(glPolygonMode(GL_FRONT_AND_BACK, GL_FILL));
	Call(glEnable(GL_DEPTH_TEST));
}

bool Engine::Graphics::CreateVulkanInstance()
{
	std::vector<const char*> layers = { "VK_LAYER_KHRONOS_validation" };

	std::vector<const char*> extensions = { VK_KHR_SURFACE_EXTENSION_NAME,
	VK_EXT_DEBUG_UTILS_EXTENSION_NAME,
	VK_EXT_DEBUG_REPORT_EXTENSION_NAME
	};

	const VkApplicationInfo AppInfo =
	{
		.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
		.pApplicationName = "Game Engine",
		.applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
		.pEngineName = "Game Engine",
		.engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
		.apiVersion = VK_API_VERSION_1_0
	};

	VkInstanceCreateInfo CreateInfo =
	{
		.sType = VK_STRUCTURE_TYPE_LOADER_INSTANCE_CREATE_INFO,
		.pNext = NULL,
		.flags = 0,
		.pApplicationInfo = &AppInfo,
		.enabledLayerCount = (uint32_t)layers.size(),
		.ppEnabledLayerNames = layers.data(),
		.enabledExtensionCount = (uint32_t)extensions.size(),
		.ppEnabledExtensionNames = extensions.data()
	};

	VkResult result = vkCreateInstance(&CreateInfo, nullptr, &m_vkInstance);
	std::println("Vulkan instance created successfully");
	return true;
}

bool Engine::Graphics::ShouldWindowClose() const
{
	return glfwWindowShouldClose(m_window);
}

GLFWwindow* Engine::Graphics::m_window = nullptr;