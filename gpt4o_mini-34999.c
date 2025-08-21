//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: satisfied
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 800

void draw_triangle(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int x3, int y3) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // White color
    SDL_Point points[4] = {
        { x1, y1 },
        { x2, y2 },
        { x3, y3 },
        { x1, y1 }, // Closing the triangle
    };
    SDL_RenderDrawLines(renderer, points, 4);
}

void sierpinski(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int x3, int y3, int depth) {
    if (depth == 0) {
        draw_triangle(renderer, x1, y1, x2, y2, x3, y3);
    } else {
        // Calculate the midpoints of each side
        int mx1 = (x1 + x2) / 2;
        int my1 = (y1 + y2) / 2;
        int mx2 = (x2 + x3) / 2;
        int my2 = (y2 + y3) / 2;
        int mx3 = (x1 + x3) / 2;
        int my3 = (y1 + y3) / 2;

        // Recursively draw the three smaller triangles
        sierpinski(renderer, x1, y1, mx1, my1, mx3, my3, depth - 1);
        sierpinski(renderer, x2, y2, mx1, my1, mx2, my2, depth - 1);
        sierpinski(renderer, x3, y3, mx2, my2, mx3, my3, depth - 1);
    }
}

int main(int argc, char *argv[]) {
    SDL_Window *window;
    SDL_Renderer *renderer;

    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL Failed to initialize: %s\n", SDL_GetError());
        return 1;
    }

    // Create a window
    window = SDL_CreateWindow("Sierpinski Triangle Fractal", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    if (!window) {
        fprintf(stderr, "Window could not be created: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Create a renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_DestroyWindow(window);
        fprintf(stderr, "Renderer could not be created: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Clear the renderer with a black color
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Black background
    SDL_RenderClear(renderer);

    // Draw the Sierpinski triangle
    // Define the corners of the triangle
    int x1 = WINDOW_WIDTH / 2;
    int y1 = 50;
    int x2 = 50;
    int y2 = WINDOW_HEIGHT - 50;
    int x3 = WINDOW_WIDTH - 50;
    int y3 = WINDOW_HEIGHT - 50;
    
    int depth = 5; // Depth of recursion
    sierpinski(renderer, x1, y1, x2, y2, x3, y3, depth);

    // Present the renderer
    SDL_RenderPresent(renderer);

    // Wait for user to close the window
    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }
    }

    // Clean up
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}