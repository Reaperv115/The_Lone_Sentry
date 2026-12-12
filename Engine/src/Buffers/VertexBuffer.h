#pragma once
#include "Core.h"

namespace Engine
{
	class VertexBuffer
	{
	public:
		VertexBuffer() = default;
		VertexBuffer(const void* data, unsigned int size);
		~VertexBuffer();

		void Bind() const;
		void Unbind() const;
	private:
		unsigned int id;
	};
}