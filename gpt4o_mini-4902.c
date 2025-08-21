//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>

// Function to draw the Sierpiński Triangle
void drawTriangle(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int x3, int y3) {
    SDL_SetRenderDrawColor(renderer, rand() % 256, rand() % 256, rand() % 256, 255); // Random color
    SDL_Point points[4] = {
        {x1, y1},
        {x2, y2},
        {x3, y3},
        {x1, y1} // Closing the triangle
    };
    SDL_RenderDrawLines(renderer, points, 4);
}

// Recursive function to create the Sierpiński Triangle
void sierpinski(SDL_Renderer *renderer, int x1, int y1, int x2, int y2, int x3, int y3, int depth) {
    if (depth == 0) {
        drawTriangle(renderer, x1, y1, x2, y2, x3, y3);
    } else {
        int midX1 = (x1 + x2) / 2;
        int midY1 = (y1 + y2) / 2;

        int midX2 = (x2 + x3) / 2;
        int midY2 = (y2 + y3) / 2;

        int midX3 = (x3 + x1) / 2;
        int midY3 = (y3 + y1) / 2;

        // Recursively create the three smaller triangles
        sierpinski(renderer, x1, y1, midX1, midY1, midX3, midY3, depth - 1);
        sierpinski(renderer, x2, y2, midX1, midY1, midX2, midY2, depth - 1);
        sierpinski(renderer, x3, y3, midX2, midY2, midX3, midY3, depth - 1);
    }
}

int main(int argc, char *argv[]) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // Create a window
    SDL_Window *window = SDL_CreateWindow("Sierpiński Triangle Fractal",
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED,
                                          800, 600,
                                          SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Create a renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Could not create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Clear the renderer
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // White background
    SDL_RenderClear(renderer);

    // Set the depth of the Sierpiński triangle
    int depth = 6; // Change this for more complexity
    int x1 = 400, y1 = 50;  // Top vertex
    int x2 = 50, y2 = 550;  // Bottom-left vertex
    int x3 = 750, y3 = 550; // Bottom-right vertex

    // Generate the fractal!
    sierpinski(renderer, x1, y1, x2, y2, x3, y3, depth);

    // Present the renderer to the screen
    SDL_RenderPresent(renderer);

    // Wait for a few seconds
    SDL_Delay(5000);

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}