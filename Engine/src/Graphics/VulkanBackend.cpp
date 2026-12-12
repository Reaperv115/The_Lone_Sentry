#include "gepch.h"
#include "VulkanBackend.h"

bool Graphics::VulkanBackend::OnInitialize(const Engine::GameWindowSettings& windowsettings)
{
	return true;
}

Graphics::FrameStatus Graphics::VulkanBackend::BeginFrame()
{
	return FrameStatus::Ready;
}

bool Graphics::VulkanBackend::EndFrame()
{
	return true;
}

bool Graphics::VulkanBackend::CreateVulkanInstance()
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
		.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
		.pNext = NULL,
		.flags = 0,
		.pApplicationInfo = &AppInfo,
		.enabledLayerCount = (uint32_t)layers.size(),
		.ppEnabledLayerNames = layers.data(),
		.enabledExtensionCount = (uint32_t)extensions.size(),
		.ppEnabledExtensionNames = extensions.data()
	};

	VkResult result = vkCreateInstance(&CreateInfo, nullptr, &m_vkinstance);
	std::println("Vulkan instance created successfully");
	return true;
}

bool Graphics::VulkanBackend::ShouldWindowClose() const
{
	return true;
}

GLFWwindow* Graphics::VulkanBackend::m_window;
