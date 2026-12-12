#pragma once
#include "GraphicsBackend.h"
#include "GameWindowSettings.h"
#include <vulkan/vulkan.h>

namespace Graphics
{
	class VulkanBackend : public Graphics::GraphicsBackend
	{
	public:
		bool OnInitialize(const Engine::GameWindowSettings& windowsettings) override;
		FrameStatus BeginFrame() override;
		virtual bool EndFrame() override;
		//void SetAPIFlags();
		bool CreateVulkanInstance();
		static inline GLFWwindow* GetNativeWindow() { return m_window; }
		bool ShouldWindowClose() const;
	private:
		static GLFWwindow* m_window;
		VkInstance m_vkinstance;
		float m_windowWidth, m_windowHeight;
		std::string m_windowTitle;
		friend class Engine::GameWindowSettings;
	};
}