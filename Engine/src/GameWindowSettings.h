#pragma once
#include <string>

namespace Engine
{
	struct GameWindowSettings
	{
		GameWindowSettings() = delete;

		static float GetWidth() { return m_width; }
		static float GetHeight() { return m_height; }
		static float GetAspect() { return m_aspect; }
		static float GetCameraSize() { return m_camerasize; }
		static float GetHalfWidth() { return m_halfwidth; }
		static float GetHalfHeight() { return m_halfheight; }

		static float GetLeft() { return m_left; }
		static float GetRight() { return m_right; }
		static float GetBottom() { return m_bottom; }
		static float GetTop() { return m_top; }
		static std::string GetTitle() { return m_title; }
	private:
		static float m_width;
		static float m_height;
		static float m_aspect;

		static float m_camerasize;
		static float m_halfwidth;
		static float m_halfheight;

		static float m_left;
		static float m_right;
		static float m_bottom;
		static float m_top;

		static std::string m_title;
	};
}