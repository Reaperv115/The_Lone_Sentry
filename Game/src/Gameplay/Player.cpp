#include "gepch.h"
#include "Player.h"


Gameplay::Player::Player()
	: shotLoaded(true), m_speed(5.0f)
{
	m_transform.m_scalar = 1.0f;
}

Gameplay::Player::~Player()
{

}

void Gameplay::Player::OnInit()
{
	m_transform.m_position = glm::vec3(0.0f, 0.0f, 0.0f);

	
}

void Gameplay::Player::OnUpdate(GLFWwindow* window, float dt)
{
	glm::vec2 mousePos = Tools::Utilities::GetMouseWorldPos(window);
	glm::vec3 target = glm::vec3(mousePos, 0.0f);

	// calculate angle from sprite to mouse
	float dx = mousePos.x - m_transform.m_position.x;
	float dy = mousePos.y - m_transform.m_position.y;

	float aimoffsetdegrees = 5.0f;
	float aimoffsetradians = glm::radians(aimoffsetdegrees);
	m_transform.m_rotationAngle = atan2f(dy, dx) - glm::half_pi<float>();
	//std::println("player rotation angle: {}", m_transform.m_rotationAngle);

	if (Engine::Input::IsKeyDown('W'))
	{
		m_transform.m_position += m_defaultupvector * m_speed * dt;
	}
	if (Engine::Input::IsKeyDown('A'))
	{
		m_transform.m_position += m_defaultleftvector * m_speed * dt;
	}
	if (Engine::Input::IsKeyDown('S'))
	{
		m_transform.m_position += m_defaultdownvector * m_speed * dt;
	}
	if (Engine::Input::IsKeyDown('D'))
	{
		m_transform.m_position += m_defaultrightvector * m_speed * dt;
	}

	if (Engine::Input::IsMouseButtonPressed(0))
	{
		loadout.ShootNormalShot(m_transform.m_position, target);
	}

	if (Engine::Input::IsMouseButtonPressed(1))
	{
		loadout.ShootPowerShot(m_transform.m_position, target);
	}
}

void Gameplay::Player::OnUpdate(float dt)
{

}

void Gameplay::Player::OnRender()
{
	Renderer::OpenGLRendererFrontend::DrawStaticPlayerTriangle(m_transform.m_position, m_transform.m_rotationAngle, m_transform.m_scalar);
	loadout.OnRender();
}
