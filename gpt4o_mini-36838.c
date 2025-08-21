//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 100

// Function to map the pixel coordinates to the complex plane
void map_to_complex(double x, double y, double *real, double *imag) {
    *real = (x / WIDTH) * 3.0 - 2.0; // Adjust for the x range of -2.0 to 1.0
    *imag = (y / HEIGHT) * 2.0 - 1.0; // Adjust for the y range of -1.0 to 1.0
}

// Function to generate the Mandelbrot set
int mandelbrot(double real, double imag) {
    double z_real = real, z_imag = imag;
    int iteration = 0;

    while (z_real * z_real + z_imag * z_imag <= 4 && iteration < MAX_ITER) {
        double temp_real = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2 * z_real * z_imag + imag;
        z_real = temp_real;
        iteration++;
    }
    return iteration;
}

// Function to display the Mandelbrot set in an SDL window
void draw_mandelbrot(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real, imag;
            map_to_complex(x, y, &real, &imag);
            int iter_count = mandelbrot(real, imag);

            // Color based on the number of iterations
            int color = (int)(255 * ((double)iter_count / MAX_ITER));
            SDL_SetRenderDrawColor(renderer, color, color, color, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Window *window = SDL_CreateWindow("Mandelbrot Set", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        fprintf(stderr, "Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        fprintf(stderr, "Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Main loop flag
    int running = 1;
    SDL_Event event;

    // Rendering the Mandelbrot set
    draw_mandelbrot(renderer);
    SDL_RenderPresent(renderer);

    // Main event loop
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT || (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) {
                running = 0;
            }
        }
    }

    // Cleanup and exit
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_SUCCESS;
}