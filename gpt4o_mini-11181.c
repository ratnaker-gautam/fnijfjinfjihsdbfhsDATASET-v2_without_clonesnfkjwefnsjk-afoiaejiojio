//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 600

// Function for drawing tree branches
void drawBranch(SDL_Renderer *renderer, int x1, int y1, double angle, int length, int depth) {
    if (depth == 0) {
        return;
    }

    // Calculate the end point of the branch
    int x2 = x1 + (int)(length * cos(angle));
    int y2 = y1 - (int)(length * sin(angle));

    // Draw the branch
    SDL_RenderDrawLine(renderer, x1, y1, x2, y2);

    // Recursively draw the next branches
    drawBranch(renderer, x2, y2, angle + M_PI / 6, length * 0.7, depth - 1); // Right branch
    drawBranch(renderer, x2, y2, angle - M_PI / 6, length * 0.7, depth - 1); // Left branch
}

// Main function to initiate the SDL environment and draw the tree
int main(int argc, char *argv[]) {
    SDL_Window *window;
    SDL_Renderer *renderer;

    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    // Create window
    window = SDL_CreateWindow("Fractal Tree (Recursive)", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Create renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Set draw color (brown)
    SDL_SetRenderDrawColor(renderer, 139, 69, 19, 255); 

    // Clear screen
    SDL_RenderClear(renderer);

    // Set initial branch parameters
    int initial_length = 100;
    drawBranch(renderer, WIDTH / 2, HEIGHT, -M_PI / 2, initial_length, 5); // Start drawing the tree

    // Present the rendered frame
    SDL_RenderPresent(renderer);

    // Wait for a while before quitting
    SDL_Delay(5000);

    // Clean up and close SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}