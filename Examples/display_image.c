#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_render.h"
#include "SDL_stdinc.h"
#include "SDL_surface.h"
#include "SDL_video.h"
#include <SDL.h>
#include <stdbool.h>

int main(int argc, char ** argv) 
{
    bool quit = false;
    SDL_Event event;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL_Init error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window * window = SDL_CreateWindow(
        "SDL2 Displaying Image", 
        SDL_WINDOWPOS_UNDEFINED, 
        SDL_WINDOWPOS_UNDEFINED, 
        640, 
        480, 
    0
    );

    SDL_Renderer * renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_Surface * image = SDL_LoadBMP("./Content/sea.bmp");
    if (!image) {
        printf("Failed to load BMP: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Texture * texture = SDL_CreateTextureFromSurface(renderer,image);

    while (!quit)
    {
        SDL_WaitEvent(&event);

        switch (event.type) {
            case SDL_QUIT:
                quit = true;
                break;
        }

        SDL_Rect dstrect = {5, 5, 320, 240};
        SDL_RenderCopy(renderer,texture, NULL, &dstrect);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_FreeSurface(image);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
