#pragma once
#include <string>

namespace Engine
{
	struct GameWindowSettings
	{
		float m_width = 1920;
		float m_height = 1080;
		float m_aspect = m_width / m_height;

		float m_camerasize = 5.0f;
		float m_halfwidth = m_camerasize * m_aspect;
		float m_halfheight = m_camerasize;

		float m_left = -m_halfwidth;
		float m_right = m_halfwidth;
		float m_bottom = -m_halfheight;
		float m_top = m_halfheight;
		std::string m_title = "Game Window";
	};
}