#pragma once
#include "Core.h"
#include <string>
#include "Graphics/OpenGLContext.h"
#include <vulkan/vulkan.h>

struct GLFWwindow;

namespace Engine
{
	class Graphics
	{
	public:
		Graphics(float width, float height, const std::string& windowname);
		~Graphics() = default;

		bool OnInit();
		void SetAPIFlags();

		bool CreateVulkanInstance();

		static inline GLFWwindow* GetNativeWindow() { return m_window; }

		bool ShouldWindowClose() const;
	private:
		static GLFWwindow* m_window;
		VkInstance m_vkInstance;

		float m_windowWidth, m_windowHeight;
		std::string m_windowTitle;
	};
}