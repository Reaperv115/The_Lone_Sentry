#pragma once
#include "GraphicsBackend.h"
#include "GameWindowSettings.h"
#include <vulkan/vulkan.h>

namespace Graphics
{
	class VulkanBackend : public Graphics::GraphicsBackend
	{
	public:
		bool OnInitialize() override;
		FrameStatus BeginFrame() override;
		virtual bool EndFrame() override;
		//void SetAPIFlags();
		bool CreateVulkanInstance();
		void CreateDebugCallback();
		static inline GLFWwindow* GetNativeWindow() { return m_window; }
		bool ShouldWindowClose() const;
	private:
		static GLFWwindow* m_window;
		VkInstance m_vkinstance;
		VkDebugUtilsMessengerEXT m_debugmessenger = VK_NULL_HANDLE;
		float m_windowWidth, m_windowHeight;
		std::string m_windowTitle;
		friend class Engine::GameWindowSettings;
	};

	const char* GetDebugSeverity(VkDebugUtilsMessageSeverityFlagBitsEXT severity);
	const char* GetDebugType(VkDebugUtilsMessageTypeFlagsEXT type);

	
}