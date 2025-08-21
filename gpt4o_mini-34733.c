//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: statistical
#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

// Function to map the pixel coordinates to the complex plane
double mapToReal(int x) {
    return (x - WIDTH / 2.0) * 4.0 / WIDTH; // Adjust to suitable range
}

double mapToImaginary(int y) {
    return (y - HEIGHT / 2.0) * 4.0 / WIDTH; // Adjust to suitable range
}

// Function to calculate the color based on the iteration count
int getColor(int iterations) {
    if (iterations == MAX_ITER) {
        return 0; // Black for points in the set
    }
    // Color gradient based on the number of iterations
    return (255 * iterations) / MAX_ITER; // Grayscale
}

void drawMandelbrot(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = mapToReal(x);
            double imaginary = mapToImaginary(y);
            double cReal = real;
            double cImaginary = imaginary;
            int iterations;

            // Initialize the complex number
            double zReal = 0.0;
            double zImaginary = 0.0;

            // Mandelbrot iteration
            for (iterations = 0; iterations < MAX_ITER; iterations++) {
                double zRealTemp = zReal * zReal - zImaginary * zImaginary + cReal;
                double zImaginaryTemp = 2 * zReal * zImaginary + cImaginary;

                zReal = zRealTemp;
                zImaginary = zImaginaryTemp;

                if (zReal * zReal + zImaginary * zImaginary > 4.0) {
                    break; // Escape condition
                }
            }

            // Set pixel color
            int color = getColor(iterations);
            SDL_SetRenderDrawColor(renderer, color, color, color, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    // Create window
    SDL_Window *window = SDL_CreateWindow("Mandelbrot Fractal", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, 0);
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Create renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Could not create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Render the Mandelbrot fractal
    drawMandelbrot(renderer);

    // Present the render
    SDL_RenderPresent(renderer);

    // Wait for a while
    SDL_Delay(5000); // Display the window for 5 seconds

    // Clean up
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}