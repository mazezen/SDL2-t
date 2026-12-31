#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_pixels.h"
#include "SDL_surface.h"
#include "SDL_timer.h"
#include "SDL_video.h"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <SDL.h>
#include <type_traits>

using namespace std;

int main(int argc, char** args) {

    SDL_Surface* winSurface = NULL;
    SDL_Window* window = NULL;

    // Initialize SDL. SDL_Init will return -1 if it fails.
    if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
        cout << "Error initializing SDL: " << SDL_GetError() << endl;
        return 1;
    }

    // Create our window
    window = SDL_CreateWindow(
        "Exmaple", 
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED, 
        1280, 
        720, 
        SDL_WINDOW_SHOWN
    );
    
    // Make sure creating the window succeeded
    if (!window) {
        cout << "Error creating window: " << SDL_GetError() << endl;
        SDL_Quit();
        return 1;
    }

    // Get the surface from the window
    winSurface = SDL_GetWindowSurface(window);

    // Make sure getting the surface succeeded
    if (!winSurface) {
        cout << "Error getting surface: " << SDL_GetError() << endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Fill the window with a white rectangle
    SDL_FillRect(winSurface, NULL, SDL_MapRGB(
        winSurface->format, 255, 255, 255));

    // Update the window display
    SDL_UpdateWindowSurface(window);

    bool running = true;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }
        SDL_Delay(16);
    }

    // Destroy the window. This will also destroy the surface
    SDL_DestroyWindow(window);

    SDL_Quit();

    return 0;
}
