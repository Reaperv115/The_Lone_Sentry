#pragma once
#include "Core.h"
#include <string>


namespace Engine
{
	class Texture
	{
	public:
		Texture() = default;
		Texture(const std::string& filepath);
		~Texture();

		bool OnInit();

		void Bind(unsigned int slot = 0) const;
		void UnBind();

		int GetWidth() const { return width; }
		int GetHeight() const { return height; }

	private:
		unsigned int id;
		int width, height, channels;
		std::string m_filepath;
	};
}

