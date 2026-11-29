#include <print>
#include "Application.h"


int main()
{
	Application app;
	if (!app.OnInit())
	{
		std::println("FAILED to initialize Application");
	}
	return 0;





	
}