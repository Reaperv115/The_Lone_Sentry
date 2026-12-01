#include "gepch.h"
#include "Camera.h"

Engine::Camera::Camera()
	:m_eyeposition(glm::vec3(0.0f, 0.0f, 3.0f))
{
	m_viewMatrix = glm::lookAt(m_eyeposition, { 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f });
	m_projectionMatrix = glm::ortho(-m_aspect * m_fov, m_aspect * m_fov, -m_fov, m_fov, 0.1f, 1000.0f);
}

glm::mat4x4 Engine::Camera::GetModelViewProjectionMatrix(const glm::mat4x4 modelWorldmat)
{
	return instance.GetModelViewProjectionMatrixImpl(modelWorldmat);
}

glm::mat4x4 Engine::Camera::GetModelViewProjectionMatrixImpl(const glm::mat4x4 modelWorldmat)
{
	glm::mat4 mat = m_projectionMatrix * m_viewMatrix * modelWorldmat;
	return mat;
}

void Engine::Camera::SetProjectionValues(float fov, float aspect)
{
	instance.SetProjectionValuesImpl(fov, aspect);
}

void Engine::Camera::SetProjectionValuesImpl(float fov, float aspect)
{
	m_projectionMatrix = glm::ortho(-aspect * fov, aspect * fov, -fov, fov, 0.1f, 1.000f);
}

Engine::Camera Engine::Camera::instance = Camera();
