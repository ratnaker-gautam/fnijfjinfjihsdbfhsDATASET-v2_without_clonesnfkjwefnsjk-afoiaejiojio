//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>

#define WIDTH 640
#define HEIGHT 480

//Initialize SDL
int main(int argc, char *argv[]) {
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Surface *screen = NULL;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL couldn't initialize! SDL Error: %s\n", SDL_GetError());
        return 1;
    }

    //Create a window
    window = SDL_CreateWindow("Space Invaders", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        printf("Failed to create window! SDL Error: %s\n", SDL_GetError());
        return 1;
    }

    //Create a renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL) {
        printf("Failed to create renderer! SDL Error: %s\n", SDL_GetError());
        return 1;
    }

    //Create a screen surface
    screen = SDL_GetWindowSurface(window);
    if (screen == NULL) {
        printf("Failed to create screen surface! SDL Error: %s\n", SDL_GetError());
        return 1;
    }

    //Set the screen as the current renderer
    SDL_SetRenderTarget(renderer, screen);
    SDL_RenderClear(renderer);

    //Render a spaceship
    SDL_Rect shipRect = { 0, 0, 50, 50 };
    SDL_RenderDrawRect(renderer, &shipRect);

    //Render an enemy
    SDL_Rect enemyRect = { 100, 100, 50, 50 };
    SDL_RenderDrawRect(renderer, &enemyRect);

    //Render a bullet
    SDL_Rect bulletRect = { 150, 150, 10, 10 };
    SDL_RenderDrawRect(renderer, &bulletRect);

    //Update the screen
    SDL_RenderPresent(renderer);

    //Main loop
    while (1) {
        //Update the screen
        SDL_RenderPresent(renderer);
    }

    //Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}