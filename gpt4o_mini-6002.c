//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: imaginative
#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define MAX_DEPTH 10

void drawBranch(SDL_Renderer *renderer, int x, int y, double angle, int depth) {
    if (depth == 0) return;

    int length = depth * 10;
    int newX = x + (int)(cos(angle) * length);
    int newY = y - (int)(sin(angle) * length);

    SDL_SetRenderDrawColor(renderer, 139, 69, 19, 255); // brown for the branches
    SDL_RenderDrawLine(renderer, x, y, newX, newY);
    
    // Recur for two branches, adjusting the angle
    drawBranch(renderer, newX, newY, angle - M_PI / 6, depth - 1); // Left branch
    drawBranch(renderer, newX, newY, angle + M_PI / 6, depth - 1); // Right branch
}

void renderFractalTree(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 135, 206, 235, 255); // sky blue background
    SDL_RenderClear(renderer);

    // Start drawing the tree 
    drawBranch(renderer, WINDOW_WIDTH / 2, WINDOW_HEIGHT, -M_PI / 2, MAX_DEPTH);

    SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Fractal Tree",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT, 
        SDL_WINDOW_SHOWN);
    
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Could not create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    renderFractalTree(renderer);
    
    // Main loop to keep window open
    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}