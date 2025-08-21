//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 600

double complex c = -.7 + .27i;

int escapeRadius = 2;
int maxIterations = 200;

int main() {
    SDL_Window *window = SDL_CreateWindow("Mandelbrot Explorer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    if (window == NULL) {
        fprintf(stderr, "Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        fprintf(stderr, "Error: %s\n", SDL_GetError());
        return 1;
    }

    double minX = -2.0;
    double maxX = 2.0;
    double minY = -1.5;
    double maxY = 1.5;

    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            } else if (event.type == SDL_MOUSEWHEEL) {
                if (event.wheel.y > 0) {
                    double scale = 1.1;
                    minX *= scale;
                    maxX *= scale;
                    minY *= scale;
                    maxY *= scale;
                } else if (event.wheel.y < 0) {
                    double scale = 0.9;
                    minX *= scale;
                    maxX *= scale;
                    minY *= scale;
                    maxY *= scale;
                }
            } else if (event.type == SDL_MOUSEBUTTONDOWN) {
                if (event.button.button == SDL_BUTTON_LEFT) {
                    double x = event.button.x - WIDTH / 2;
                    double y = event.button.y - HEIGHT / 2;
                    double scale = 0.5;
                    minX += x * scale;
                    maxX += x * scale;
                    minY += y * scale;
                    maxY += y * scale;
                } else if (event.button.button == SDL_BUTTON_RIGHT) {
                    c = drand48() * 4 - 2 + drand48() * 4i - 2i;
                }
            }
        }

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                double cx = minX + (maxX - minX) * x / WIDTH;
                double cy = minY + (maxY - minY) * y / HEIGHT;
                double complex z = cx + cy * I;

                int iterations = 0;
                while (iterations < maxIterations && cabs(z) < escapeRadius) {
                    z = z * z + c;
                    iterations++;
                }

                if (iterations < maxIterations) {
                    SDL_SetRenderDrawColor(renderer, 255 * iterations / maxIterations, 255 - 255 * iterations / maxIterations, 0, 255);
                } else {
                    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
                }
                SDL_RenderDrawPoint(renderer, x, y);
            }
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}