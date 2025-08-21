//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <SDL2/SDL.h>

// Constants for the window size and iterations
#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 100

// Function to map a point in the complex plane to a pixel on the screen
void drawFractal(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            // Scale the pixel coordinates to the complex plane
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;

            // Initialize the complex number
            double z_real = 0.0;
            double z_imag = 0.0;

            int iterations = 0;
            // Begin the fractal iteration
            while (z_real * z_real + z_imag * z_imag < 4 && iterations < MAX_ITER) {
                double z_real_temp = z_real * z_real - z_imag * z_imag + real;
                z_imag = 2 * z_real * z_imag + imag;
                z_real = z_real_temp;
                iterations++;
            }

            // Create a color based on the number of iterations
            if (iterations == MAX_ITER) {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Black for points in the set
            } else {
                // Color gradients based on the iteration count
                int color = (iterations * 255 / MAX_ITER);
                SDL_SetRenderDrawColor(renderer, color % 256, 100, 150, 255);
            }
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    // Romantic window title
    printf("Welcome to the Fractal Love Project!\n");
    
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    // Create a window
    SDL_Window *window = SDL_CreateWindow("Fractal: A Love Story in Code",
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED,
                                          WIDTH, HEIGHT,
                                          SDL_WINDOW_SHOWN);

    if (!window) {
        fprintf(stderr, "Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Create a renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Renderer could not be created! SDL Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Draw the fractal
    drawFractal(renderer);

    // Present the results on the screen
    SDL_RenderPresent(renderer);

    // Romantic pause to enjoy the view
    SDL_Delay(5000);  // Wait for 5 seconds

    // Cleanup SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    // Whisper sweet nothings in code
    printf("Let the beauty of fractals weave a love story...\n");
    return 0;
}