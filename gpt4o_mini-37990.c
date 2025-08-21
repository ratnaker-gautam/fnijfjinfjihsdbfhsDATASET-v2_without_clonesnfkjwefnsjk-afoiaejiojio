//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    double r;
    double i;
} complex_t;

complex_t complex_square(complex_t c) {
    complex_t result;
    result.r = c.r * c.r - c.i * c.i;
    result.i = 2 * c.r * c.i;
    return result;
}

double complex_magnitude(complex_t c) {
    return sqrt(c.r * c.r + c.i * c.i);
}

int mandelbrot(complex_t c) {
    complex_t z = {0};
    int iter;
    
    for (iter = 0; iter < MAX_ITER; iter++) {
        if (complex_magnitude(z) > 2) {
            break;
        }
        z = complex_square(z);
        z.r += c.r;
        z.i += c.i;
    }
    
    return iter;
}

void draw_mandelbrot(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            complex_t c = {real, imag};
            int iterations = mandelbrot(c);
            int color_value = (int)(255.0 * iterations / MAX_ITER);
            SDL_SetRenderDrawColor(renderer, color_value, color_value, color_value, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }
    
    SDL_Window *window = SDL_CreateWindow("Mandelbrot Set Fractal", 
                                          SDL_WINDOWPOS_CENTERED, 
                                          SDL_WINDOWPOS_CENTERED, 
                                          WIDTH, HEIGHT, 
                                          SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_DestroyWindow(window);
        fprintf(stderr, "SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_RenderClear(renderer);
    draw_mandelbrot(renderer);
    SDL_RenderPresent(renderer);
    
    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }
    }
    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}