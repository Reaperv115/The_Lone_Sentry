#pragma once
#include "GameWindowSettings.h"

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
		virtual bool Initialize(const Engine::GameWindowSettings& windowsettings) = 0;
		virtual FrameStatus BeginFrame() = 0;
		virtual bool EndFrame() = 0;
		virtual bool ShouldWindowClose() const = 0;
	};
}