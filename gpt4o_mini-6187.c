//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: Alan Turing
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

int mandelbrot(double real, double imag) {
    double zReal = real;
    double zImag = imag;
    int n;

    for (n = 0; n < MAX_ITER; n++) {
        double zReal2 = zReal * zReal;
        double zImag2 = zImag * zImag;

        if (zReal2 + zImag2 > 4.0) {
            break; // Escape condition
        }

        zImag = 2 * zReal * zImag + imag;
        zReal = zReal2 - zImag2 + real;
    }
    return n; // Return the number of iterations
}

void render(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = (x - WIDTH / 2.0) / (WIDTH / 4.0);
            double imag = (y - HEIGHT / 2.0) / (HEIGHT / 4.0);
            int iter = mandelbrot(real, imag);

            // Map to color
            int colorValue = (iter == MAX_ITER) ? 0 : (iter * 255 / MAX_ITER);
            SDL_SetRenderDrawColor(renderer, colorValue, colorValue, colorValue, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Unable to initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Mandelbrot Set",
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED,
                                          WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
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

    // Render the Mandelbrot set
    render(renderer);
    
    // Present the renderer
    SDL_RenderPresent(renderer);

    // Wait for 5 seconds before closing
    SDL_Delay(5000);

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}