#pragma once
#include "GameWindowSettings.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Graphics
{
	enum class FrameStatus
	{
		Ready,
		Skip,
		Error
	};

	enum RendererAPI
	{
		OpenGL,
		Vulkan
	};
	
	class GraphicsBackend
	{
	public: 
		virtual ~GraphicsBackend() = default;
		virtual bool OnInitialize(const Engine::GameWindowSettings& windowsettings) = 0;
		virtual FrameStatus BeginFrame() = 0;
		virtual bool EndFrame() = 0;
		virtual bool ShouldWindowClose() const = 0;

		const unsigned int m_numshaders = 13;
	};
}