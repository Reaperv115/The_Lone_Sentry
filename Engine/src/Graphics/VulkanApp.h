#pragma once
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

namespace Engine
{

	class VulkanApp
	{
	public:
		VulkanApp();

		bool OnInit();
		bool CreateInstance();
		void CreateDebugCallback();

		static const char* GetDebugType(VkDebugUtilsMessageTypeFlagsEXT type);
		static const char* GetDebugSeverityString(VkDebugUtilsMessageSeverityFlagBitsEXT severity);
	private:
		VkInstance m_instance = VK_NULL_HANDLE;
		VkDebugUtilsMessengerEXT m_debuggermessenger = VK_NULL_HANDLE;
	};
}

static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(
	VkDebugUtilsMessageSeverityFlagBitsEXT severity,
	VkDebugUtilsMessageTypeFlagsEXT type,
	const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
	void* pUserData
);