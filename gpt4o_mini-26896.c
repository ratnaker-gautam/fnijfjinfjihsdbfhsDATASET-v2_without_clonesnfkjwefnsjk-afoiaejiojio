//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 100

typedef struct {
    unsigned char r, g, b;
} Color;

// Function to compute color based on the number of iterations
Color getColor(int iterations) {
    Color color;
    if (iterations == MAX_ITER) {
        color.r = 0;
        color.g = 0;
        color.b = 0;
    } else {
        color.r = (iterations * 9) % 256;
        color.g = (iterations * 6) % 256;
        color.b = (iterations * 3) % 256;
    }
    return color;
}

// Function to generate the Mandelbrot set
void generateMandelbrot(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double zx = 0;
            double zy = 0;
            double cX = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double cY = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            int iterations = 0;

            while (zx * zx + zy * zy < 4 && iterations < MAX_ITER) {
                double tmp = zx * zx - zy * zy + cX;
                zy = 2.0 * zx * zy + cY;
                zx = tmp;
                iterations++;
            }

            Color color = getColor(iterations);
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    // Create window
    window = SDL_CreateWindow("Mandelbrot Fractal",
                                SDL_WINDOWPOS_UNDEFINED, 
                                SDL_WINDOWPOS_UNDEFINED, 
                                WIDTH, HEIGHT, 
                                SDL_WINDOW_SHOWN);
    if (window == NULL) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Create renderer for window
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        printf("Renderer could not be created! SDL Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Generate and render the Mandelbrot set
    generateMandelbrot(renderer);

    // Present the rendered content
    SDL_RenderPresent(renderer);

    // Wait for 5 seconds to view the fractal
    SDL_Delay(5000);

    // Clean up resources
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}