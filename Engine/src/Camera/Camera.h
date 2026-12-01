#pragma once
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

namespace Engine
{
	class Camera
	{
	public:
		Camera();

		static glm::mat4x4 GetModelViewProjectionMatrix(const glm::mat4x4 modelWorldmat);
		glm::mat4x4 GetModelViewProjectionMatrixImpl(const glm::mat4x4 modelWorldmat);

		static void SetProjectionValues(float fov, float aspect);
		void SetProjectionValuesImpl(float fov, float aspect);

		float GetAspectRatio() const { return m_aspect; }
		static float GetAspectRatioStatic() { return instance.GetAspectRatio(); }

		float GetFoV() const { return m_fov; }
		static float GetFoVStatic() { return instance.GetFoV(); }

		glm::vec3& GetEyePosition() { return m_eyeposition; }
		static glm::vec3& GetEyePositionStatic() { return instance.GetEyePosition(); }
	private:
		float m_fov = 5.0f;
		glm::mat4x4 m_viewMatrix, m_projectionMatrix;
		float m_aspect = 1920.0f / 1080.0f;
		glm::vec3 m_eyeposition;

		static Camera instance;
	};
}

