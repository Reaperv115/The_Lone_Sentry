#include "gepch.h"
#include "VulkanApp.h"

Engine::VulkanApp::VulkanApp()
{

}

bool Engine::VulkanApp::OnInit()
{
	if (!glfwInit())
	{
		std::println("FAILED to initialize GLFW");
		return -1;
	}
	if (!glfwVulkanSupported())
	{
		std::println("GLFW Vulkan not supported");
		return -1;
	}
	if (!CreateInstance())
	{
		std::println("FAILED to create vulkan instance");
		return false;
	}
	return true;
}

bool Engine::VulkanApp::CreateInstance()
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

	VkResult result = vkCreateInstance(&CreateInfo, nullptr, &m_instance);
	std::println("Vulkan instance created successfully");
	return true;
}

void Engine::VulkanApp::CreateDebugCallback()
{
	VkDebugUtilsMessengerCreateInfoEXT messengercreateinfo = {
		.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
		.pNext = NULL,
		.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
		VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
		.pfnUserCallback = &DebugCallback,
		.pUserData = NULL
	};

	PFN_vkCreateDebugUtilsMessengerEXT vkCreateDebugUtilsMessenger = VK_NULL_HANDLE;
	vkCreateDebugUtilsMessenger = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(m_instance, "vkCreateDebugUtilsMessengerEXT");
	if (!vkCreateDebugUtilsMessenger)
	{
		std::println("Failed to create debug callback");
		exit(-1);
	}
}

const char* Engine::VulkanApp::GetDebugType(VkDebugUtilsMessageTypeFlagsEXT type)
{
	switch (type)
	{
		case VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT:
			return "General";
		case VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT:
			return "Validation";
		case VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT:
			return "Performance";
		default:
			return "Unknown";
	}
}

const char* Engine::VulkanApp::GetDebugSeverityString(VkDebugUtilsMessageSeverityFlagBitsEXT severity)
{
	switch (severity)
	{
		case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
			return "Verbose";
		case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
			return "Info";
		case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
			return "Warning";
		case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
			return "Error";
		default:
			return "Unknown";
	}
}

VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT severity, VkDebugUtilsMessageTypeFlagsEXT type, const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData, void* pUserData)
{
	printf("Callback Message: %s\n", pCallbackData->pMessage);
	printf("Severity %s\n", Engine::VulkanApp::GetDebugSeverityString(severity));
	printf("Type %s\n", Engine::VulkanApp::GetDebugType(type));

	for (uint32_t i = 0; i < pCallbackData->objectCount; i++)
	{
		printf("Object %d: Type %d, Handle %llu, Name %s\n", i, pCallbackData->pObjects[i].objectType, pCallbackData->pObjects[i].objectHandle, pCallbackData->pObjects[i].pObjectName);
	}
	return VK_FALSE;
}
