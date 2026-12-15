#include "gepch.h"
#include "Camera.h"

Engine::Camera::Camera()
	:m_eyeposition(glm::vec3(0.0f, 0.0f, 3.0f))
{
	
}

Engine::Camera::Camera(const GameWindowSettings& settings)
	: m_eyeposition(glm::vec3(0.0f, 0.0f, 3.0f))
{
}

void Engine::Camera::OnInit(const GameWindowSettings& settings)
{
	m_instance = this;
	m_settings = &settings;
	m_aspect = settings.m_aspect;

	m_viewMatrix = glm::lookAt(m_eyeposition, { 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f });
	m_projectionMatrix = glm::ortho(settings.m_left, settings.m_right, settings.m_bottom, settings.m_top, 0.1f, 1000.0f);
}

glm::mat4x4 Engine::Camera::GetProjectionViewModelMatrix(const glm::mat4x4 modelWorldmat)
{
	return m_instance->GetProjectionViewModelMatrixImpl(modelWorldmat);
}

glm::mat4x4 Engine::Camera::GetProjectionViewModelMatrixImpl(const glm::mat4x4 modelWorldmat)
{
	glm::mat4 mat = m_projectionMatrix * m_viewMatrix * modelWorldmat;
	return mat;
}

void Engine::Camera::SetProjectionValues(float fov, float aspect)
{
	m_instance->SetProjectionValuesImpl(fov, aspect);
}

void Engine::Camera::SetProjectionValuesImpl(float fov, float aspect)
{
	m_projectionMatrix = glm::ortho(-aspect * fov, aspect * fov, m_settings->m_bottom, m_settings->m_top, 0.1f, 1.000f);
}

Engine::Camera* Engine::Camera::m_instance = nullptr;
