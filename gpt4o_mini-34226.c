//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600

unsigned int color_map(double value) {
    // Normalize the value to 0-255 for RGB color space
    if (value < 1) return (unsigned int)(value * 255) << 16; // Red
    if (value < 2) return (unsigned int)(value * 255) << 8;  // Green
    if (value < 3) return (unsigned int)(value * 255);         // Blue
    return 0; // Black outside of range
}

void draw_mandelbrot(SDL_Renderer *renderer, double min_real, double max_real, double min_imag, double max_imag, int max_iter) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = min_real + (max_real - min_real) * x / WIDTH;
            double imag = min_imag + (max_imag - min_imag) * y / HEIGHT;

            double z_real = real;
            double z_imag = imag;
            int iteration = 0;

            while (iteration < max_iter && (z_real * z_real + z_imag * z_imag) < 4.0) {
                double z_real_temp = z_real * z_real - z_imag * z_imag + real;
                z_imag = 2 * z_real * z_imag + imag;
                z_real = z_real_temp;
                iteration++;
            }

            // Map iteration count to color
            if (iteration < max_iter) {
                unsigned int color = color_map((double)iteration / max_iter);
                SDL_SetRenderDrawColor(renderer, (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, 255);
            } else {
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Black for points inside the set
            }

            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    SDL_Window *window;
    SDL_Renderer *renderer;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Failed to initialize SDL: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    window = SDL_CreateWindow("Mandelbrot Set", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    if (!window) {
        fprintf(stderr, "Failed to create window: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Failed to create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Configurable parameters
    double min_real = -2.0;
    double max_real = 1.0;
    double min_imag = -1.5;
    double max_imag = 1.5;
    int max_iter = 100;

    SDL_Event event;
    int running = 1;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            } else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_q:
                        running = 0; // Quit on 'q'
                        break;
                    case SDLK_UP:
                        min_imag += 0.1; max_imag += 0.1; // Move view up
                        break;
                    case SDLK_DOWN:
                        min_imag -= 0.1; max_imag -= 0.1; // Move view down
                        break;
                    case SDLK_LEFT:
                        min_real -= 0.1; max_real -= 0.1; // Move view left
                        break;
                    case SDLK_RIGHT:
                        min_real += 0.1; max_real += 0.1; // Move view right
                        break;
                    case SDLK_PLUS:
                    case SDLK_EQUALS:
                        max_iter += 10; // Increase max iterations
                        break;
                    case SDLK_MINUS:
                        if (max_iter > 10) max_iter -= 10; // Decrease max iterations
                        break;
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);
        draw_mandelbrot(renderer, min_real, max_real, min_imag, max_imag, max_iter);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return EXIT_SUCCESS;
}