#include "gepch.h"
#include "GameWindowSettings.h"

namespace Engine
{
	float GameWindowSettings::m_width = 1920.0f;
	float GameWindowSettings::m_height = 1080.0f;
	float GameWindowSettings::m_aspect = GameWindowSettings::m_width / GameWindowSettings::m_height;

	float GameWindowSettings::m_camerasize = 5.0f;
	float GameWindowSettings::m_halfwidth = GameWindowSettings::m_camerasize * GameWindowSettings::m_aspect;
	float GameWindowSettings::m_halfheight = GameWindowSettings::m_camerasize;

	float GameWindowSettings::m_left = -GameWindowSettings::m_halfwidth;
	float GameWindowSettings::m_right = GameWindowSettings::m_halfwidth;
	float GameWindowSettings::m_bottom = -GameWindowSettings::m_halfheight;
	float GameWindowSettings::m_top = GameWindowSettings::m_halfheight;
	std::string GameWindowSettings::m_title = "Game Engine";
}