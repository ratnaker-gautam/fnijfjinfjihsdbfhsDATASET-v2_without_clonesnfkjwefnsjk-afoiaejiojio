//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 800
#define ITERATIONS 1000

typedef struct {
    double real;
    double imag;
} Complex;

Complex complex_square(Complex c) {
    Complex result;
    result.real = c.real * c.real - c.imag * c.imag;
    result.imag = 2 * c.real * c.imag;
    return result;
}

double complex_modulus(Complex c) {
    return sqrt(c.real * c.real + c.imag * c.imag);
}

int mandelbrot(Complex c) {
    Complex z = {0, 0};
    int iterations = 0;

    while (complex_modulus(z) <= 2 && iterations < ITERATIONS) {
        z = complex_square(z);
        z.real += c.real;
        z.imag += c.imag;
        iterations++;
    }
    return iterations;
}

void render_mandelbrot(SDL_Renderer* renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            Complex c;
            c.real = (x - WIDTH / 2.0) / (WIDTH / 4.0);
            c.imag = (y - HEIGHT / 2.0) / (HEIGHT / 4.0);

            int iterations = mandelbrot(c);
            int color = (iterations == ITERATIONS) ? 0 : (iterations % 256);

            SDL_SetRenderDrawColor(renderer, color, color * 2, 255 - color, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char** argv) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Mandelbrot Fractal",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          WIDTH, HEIGHT,
                                          0);
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Could not create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    render_mandelbrot(renderer);
    SDL_RenderPresent(renderer);

    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }
        SDL_Delay(10); // Prevent CPU overload
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}