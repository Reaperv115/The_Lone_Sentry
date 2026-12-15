#pragma once
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "GameWindowSettings.h"

namespace Engine
{
	class Camera
	{
	public:
		Camera();
		Camera(const GameWindowSettings& settings);

		void OnInit(const GameWindowSettings& settings);

		static glm::mat4x4 GetProjectionViewModelMatrix(const glm::mat4x4 modelWorldmat);
		glm::mat4x4 GetProjectionViewModelMatrixImpl(const glm::mat4x4 modelWorldmat);

		static void SetProjectionValues(float fov, float aspect);
		void SetProjectionValuesImpl(float fov, float aspect);

		float GetAspectRatio() const { return m_aspect; }
		static float GetAspectRatioStatic() { return m_instance->GetAspectRatio(); }

		float GetFoV() const { return m_fov; }
		static float GetFoVStatic() { return m_instance->GetFoV(); }

		glm::vec3& GetEyePosition() { return m_eyeposition; }
		static glm::vec3& GetEyePositionStatic() { return m_instance->GetEyePosition(); }
	private:
		float m_fov = 5.0f;
		glm::mat4x4 m_viewMatrix, m_projectionMatrix;
		float m_aspect;
		glm::vec3 m_eyeposition;
		const GameWindowSettings* m_settings;
		static Camera* m_instance;
	};
}

