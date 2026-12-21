#include "gepch.h"
#include "VulkanBackend.h"



const char* GetDebugSeverity(VkDebugUtilsMessageSeverityFlagBitsEXT severity)
{
	switch (severity)
	{
	case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
		return "VERBOSE";
	case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
		return "INFO";
	case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
		return "WARNING";
	case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
		return "ERROR";
	default:
		return "UNKNOWN";
	}
}

const char* GetDebugType(VkDebugUtilsMessageTypeFlagsEXT type)
{
	switch (type)
	{
	case VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT:
		return "GENERAL";
	case VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT:
		return "VALIDATION";
	case VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT:
		return "PERFORMANCE";
	case VK_DEBUG_UTILS_MESSAGE_TYPE_DEVICE_ADDRESS_BINDING_BIT_EXT:
		return "DEVICE_ADDRESS_BINDING";
	default:
		return "UNKNOWN";
	}
}

static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(
	VkDebugUtilsMessageSeverityFlagBitsEXT severity,
	VkDebugUtilsMessageTypeFlagsEXT type,
	const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
	void* pUserData)
{
	printf("Debug callback: %s\n", pCallbackData->pMessage);
	printf("Severity %s\n", GetDebugSeverity(severity));
	printf("Type%s\n", GetDebugType(type));
	printf("Objects");

	for (uint32_t i = 0; i < pCallbackData->objectCount; i++)
	{
		printf("%llx ", pCallbackData->pObjects[i].objectHandle);
	}

	return VK_FALSE;
}

bool Graphics::VulkanBackend::OnInitialize()
{
	CreateVulkanInstance();
	CreateDebugCallback();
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

	
	vkCreateInstance(&CreateInfo, nullptr, &m_vkinstance);
	std::println("Vulkan instance created successfully");
	return true;
}

void Graphics::VulkanBackend::CreateDebugCallback()
{
	VkDebugUtilsMessengerCreateInfoEXT MessengerCreateInfo =
	{
		.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
		.pNext = NULL,
		.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
						VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT |
						VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
		VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
		.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
		VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
		VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
		.pfnUserCallback = &DebugCallback,
		.pUserData = NULL
	};

	PFN_vkCreateDebugUtilsMessengerEXT vkdebugutilsmessenger = VK_NULL_HANDLE;
	vkdebugutilsmessenger = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(m_vkinstance, "vkCreateDebugUtilsMessengerEXT");
	if (!vkdebugutilsmessenger)
	{
		std::println("Failed to create debug utils messenger");
	}

	VkResult result = vkdebugutilsmessenger(m_vkinstance, &MessengerCreateInfo, NULL, &m_debugmessenger);
}



bool Graphics::VulkanBackend::ShouldWindowClose() const
{
	return true;
}





GLFWwindow* Graphics::VulkanBackend::m_window;
