#include "Application.h"



int main()
{
	//Engine::GameWindowSettings settings;
	Renderer::RendererAPI api = Renderer::OpenGL;
	

	auto app = Engine::CreateUnique<Engine::Application>();
	app->OnInit(api);
	app->Run();

	return 0;
}