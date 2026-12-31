#include "SDL_error.h"
#include <SDL.h>
#include <SDL_image.h>
#include <stdbool.h>

int main(int argc, char ** argv)
{
    bool quit = false;
    SDL_Event event;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL_Init error: %s\n", SDL_GetError());
    }

    if (IMG_Init(IMG_INIT_JPG) != 0) {
        printf("IMG_Init error: %s\n", SDL_GetError());
    }

    SDL_Window * window = SDL_CreateWindow(
        "SDL2 Displayint Image", 
        SDL_WINDOWPOS_UNDEFINED, 
        SDL_WINDOWPOS_UNDEFINED, 
        640, 
        480,
        0 
    );

    SDL_Renderer * renderer = SDL_CreateRenderer(window, -1, 0);
    SDL_Surface * image = IMG_Load("./Content/mountain.jpg");
    SDL_Texture * texture = SDL_CreateTextureFromSurface(renderer, image);

    while (!quit) {
        SDL_WaitEvent(&event);
        switch (event.type) {
            case SDL_QUIT:
                quit = true;
                break;
        }

        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_FreeSurface(image);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    IMG_Quit();
    SDL_Quit();

    return 0;
}
