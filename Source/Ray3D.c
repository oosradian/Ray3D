#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#define UNUSED(X) ((void) X)

int main(int argc, char** argv)
{
	SDL_Event 			event_dispatcher 	= { 0 };

	SDL_Window* 		window_instance 	= NULL;
	SDL_WindowFlags 	window_flags 		= SDL_WINDOW_KEYBOARD_GRABBED | SDL_WINDOW_MOUSE_GRABBED | SDL_WINDOW_MOUSE_RELATIVE_MODE;
	const char* 		window_title 		= "Ray3D";
	int 				window_width 		= 1024;
	int 				window_height 		= 768;

	SDL_Renderer* 		renderer_instance 	= NULL;

	bool 				is_running 			= false;

	UNUSED(argc);
	UNUSED(argv);

	if (!SDL_Init(SDL_INIT_EVENTS | SDL_INIT_VIDEO))
	{
		return 1;
	}

	window_instance = SDL_CreateWindow
	(
		window_title,
		window_width,
		window_height,
		window_flags
	);

	if (window_instance == NULL)
	{
		SDL_Quit();
		return 2;
	}

	SDL_SetWindowRelativeMouseMode(window_instance, true);
	renderer_instance = SDL_CreateRenderer(window_instance, NULL);

	if (renderer_instance == NULL)
	{
		SDL_DestroyWindow(window_instance);
		SDL_Quit();
		return 3;
	}

	is_running = true;

	while (is_running)
	{
		while (SDL_PollEvent(&event_dispatcher))
		{
			switch (event_dispatcher.type)
			{
				case SDL_EVENT_QUIT:
				{
					is_running = false;
				} break;

				case SDL_EVENT_KEY_DOWN:
				{
					switch (event_dispatcher.key.scancode)
					{
						case SDL_SCANCODE_ESCAPE:
						{
							is_running = false;
						} break;

						default:
						{

						} break;
					}
				} break;

				default:
				{

				} break;
			}
		}

		SDL_SetRenderDrawColor(renderer_instance, 0xFF, 0xFF, 0xFF, 0xFF);
		SDL_RenderClear(renderer_instance);
		SDL_RenderPresent(renderer_instance);
	}

	SDL_DestroyRenderer(renderer_instance);
	SDL_DestroyWindow(window_instance);
	SDL_Quit();

	return 0;
}