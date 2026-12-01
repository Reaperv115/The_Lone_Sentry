#include "Application.h"

int main()
{
	Engine::GameWindowSettings settings;

	auto app = Engine::CreateUnique<Engine::Application>();
	app->OnInit(settings);
	app->Run();

	return 0;
}