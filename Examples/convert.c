/*
* Loading and saving Images
* to Convert image to any other of the suppoted format
* egg: conver JPG to BMP 
 */

#include "SDL_surface.h"
#include <SDL.h>
#include <SDL_image.h>

int main(int argc, char ** argv)
{
    SDL_Surface * jpg = IMG_Load("./Content/mountain.jpg");
    SDL_SaveBMP(jpg, "./Content/out.bmp");
    SDL_FreeSurface(jpg);

    return 0;
}
