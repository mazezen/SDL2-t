#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_rect.h"
#include "SDL_render.h"
#include "SDL_stdinc.h"
#include "SDL_surface.h"
#include "SDL_video.h"
#include <SDL.h>
#include <stdbool.h>
#include <SDL_ttf.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    bool quit = false;
    SDL_Event event;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }   
    if (TTF_Init() < 0) {
        fprintf(stderr, "TTF_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "SDL_ttf in SDL2",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        480, 
        640, 
        0
    );
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    TTF_Font *font = TTF_OpenFont("/System/Library/Fonts/Helvetica.ttc",25);
    // TTF_Font *font = TTF_OpenFont("Content/arial.ttf",25);;
    if (!font) {
        fprintf(stderr, "TTF_OpenFont failed: %s\n", TTF_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Color color = {255, 255, 255};
    SDL_Surface * surface = TTF_RenderText_Solid(font, "WELCOME TO MAZEZEN LABS", color);
    if (!surface) {
        fprintf(stderr, "TTF_RenderText failed: %s\n", TTF_GetError());
        TTF_CloseFont(font);
        return 1;
    }

    SDL_Texture * texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    TTF_CloseFont(font);

    int texW = 0;
    int texH = 0;
    SDL_QueryTexture(texture, NULL, NULL, &texW, &texH);
    SDL_Rect dstRect = {
        (640 - texW) / 2 / 2,
        (480 - texH) / 2,
        texW,
        texH
    };
    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                quit = true;
            }
        }

        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255); 
        SDL_RenderClear(renderer);

        SDL_RenderCopy(renderer, texture, NULL, &dstRect); 
        SDL_RenderPresent(renderer);                       

        SDL_Delay(16);
    }


    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    SDL_Quit();

    return 0;
}
