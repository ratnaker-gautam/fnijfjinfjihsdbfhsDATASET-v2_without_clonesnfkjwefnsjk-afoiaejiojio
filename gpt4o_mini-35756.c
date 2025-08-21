//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 256

void drawMandelbrot(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            float real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            float imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            float cReal = real;
            float cImag = imag;
            int iter;

            for (iter = 0; iter < MAX_ITER; iter++) {
                float r2 = real * real;
                float i2 = imag * imag;
                if (r2 + i2 > 4.0) break;
                imag = 2.0 * real * imag + cImag;
                real = r2 - i2 + cReal;
            }

            int colorValue = (iter == MAX_ITER) ? 0 : (iter * 255 / MAX_ITER);
            SDL_SetRenderDrawColor(renderer, colorValue, colorValue, colorValue, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }
    
    SDL_Window *window = SDL_CreateWindow("Mandelbrot Fractal", 
                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
                          WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    
    drawMandelbrot(renderer);
    
    SDL_RenderPresent(renderer);
    
    // Main loop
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