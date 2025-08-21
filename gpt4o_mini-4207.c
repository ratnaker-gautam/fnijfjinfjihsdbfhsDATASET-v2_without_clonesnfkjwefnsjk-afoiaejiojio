//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

void drawPixel(SDL_Surface *surface, int x, int y, Uint32 color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        Uint32 *pixels = (Uint32 *)surface->pixels;
        pixels[(y * surface->w) + x] = color;
    }
}

void drawMandelbrot(SDL_Surface *surface) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;

            double c_real = real;
            double c_imag = imag;

            int iter;
            for (iter = 0; iter < MAX_ITER; iter++) {
                double real2 = real * real;
                double imag2 = imag * imag;

                if (real2 + imag2 > 4.0) break;

                imag = 2 * real * imag + c_imag;
                real = real2 - imag2 + c_real;
            }

            Uint32 color;
            if (iter == MAX_ITER) {
                color = SDL_MapRGB(surface->format, 0, 0, 0); // Black for inside
            } else {
                color = SDL_MapRGB(surface->format, iter % 256, (iter * 5) % 256, (iter * 10) % 256);
            }
            drawPixel(surface, x, y, color);
        }
    }
}

int main(int argc, char *argv[]) {
    SDL_Window *window;
    SDL_Surface *surface;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow("Mandelbrot Fractal", 
                              SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
                              WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    surface = SDL_GetWindowSurface(window);

    drawMandelbrot(surface);
    SDL_UpdateWindowSurface(window);

    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}