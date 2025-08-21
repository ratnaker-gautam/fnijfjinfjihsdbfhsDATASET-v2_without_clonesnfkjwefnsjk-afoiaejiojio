//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Color;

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

void drawMandelbrot(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = (x - (WIDTH / 2.0)) * 4.0 / WIDTH;
            double imaginary = (y - (HEIGHT / 2.0)) * 4.0 / HEIGHT;
            double z_real = 0.0;
            double z_imaginary = 0.0;
            int iterations = 0;

            while (z_real * z_real + z_imaginary * z_imaginary < 4.0 && iterations < MAX_ITER) {
                double temp_real = z_real * z_real - z_imaginary * z_imaginary + real;
                z_imaginary = 2.0 * z_real * z_imaginary + imaginary;
                z_real = temp_real;
                iterations++;
            }

            Color color = getColor(iterations);
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Mandelbrot Set", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, 0);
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

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    drawMandelbrot(renderer);

    SDL_RenderPresent(renderer);

    SDL_Event event;
    int quit = 0;
    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                quit = 1;
            }
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}