#include "gepch.h"
#include "Camera.h"

Engine::Camera::Camera()
{
	m_viewMatrix = glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f), { 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f });
	m_projectionMatrix = glm::ortho(-m_aspect * m_fov, m_aspect * m_fov, -m_fov, m_fov, 0.1f, 1000.0f);
}

glm::mat4x4 Engine::Camera::GetModelViewProjectionMatrix(const glm::mat4x4 modelWorldmat)
{
	return m_projectionMatrix * m_viewMatrix * modelWorldmat;
}
