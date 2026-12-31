#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_stdinc.h"
#include "SDL_surface.h"
#include "SDL_video.h"
#include <SDL.h>
#include <SDL_image.h>
#include <stdbool.h>
#include <stdio.h>

bool SaveScreenshot(SDL_Renderer *renderer, const char *filename)
{
    int widht = 0;
    int height = 0;

    if (SDL_GetRendererOutputSize(renderer, &widht, &height) != 0) {
        fprintf(stderr,"Failed to get renderer output size: %s\n", SDL_GetError());
        return false;
    }

    const Uint32 format = SDL_PIXELFORMAT_ARGB8888;
    SDL_Surface *surface = SDL_CreateRGBSurfaceWithFormat(
        0, 
        widht, 
        height, 
        32, 
        format
    );
    if (!surface) {
        fprintf(stderr, "Failed to create surface: %s\n", SDL_GetError());
        return false;
    }

    if (SDL_RenderReadPixels(
        renderer, 
        NULL, 
        format, 
        surface->pixels,
        surface->pitch
    ) != 0) {
        fprintf(stderr,"Failed to read pixels: %s\n", SDL_GetError());
        SDL_FreeSurface(surface);
        return false;
    }

    if (IMG_SaveJPG(surface, filename, 0) != 0) {
        fprintf(stderr, "Failed to save JPG: %s\n", SDL_GetError());
        SDL_FreeSurface(surface);
        return false;
    }

    SDL_FreeSurface(surface);
    printf("Screenshot saved to: %s\n", filename);
    return true;
}

int main(int argc, char **argv)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "SDL2 C Screenshot Demo (Please 'S' to Save)",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        640, 
        480,
        SDL_WINDOW_SHOWN
    );
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );
    if (!renderer) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;
    SDL_Event event;
    int screenshot_count = 1;
    char filename[64];

    while(running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            } else if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_s) {
                    snprintf(filename, sizeof(filename), "screenshot_%d.jpg", screenshot_count++);
                    SaveScreenshot(renderer, filename);
                } else if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                }
            }
        }

         SDL_SetRenderDrawColor(renderer, 30, 60, 114, 255);
        SDL_RenderClear(renderer);

        SDL_Rect rect = {250, 180, 300, 240};
        SDL_SetRenderDrawColor(renderer, 255, 180, 50, 255);
        SDL_RenderFillRect(renderer, &rect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }


    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
