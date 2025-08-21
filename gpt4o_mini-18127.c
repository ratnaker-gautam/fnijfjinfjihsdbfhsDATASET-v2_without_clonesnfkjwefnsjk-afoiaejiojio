//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    int r;
    int g;
    int b;
} Color;

// Function to map the number of iterations to a color
Color getColor(int iterations) {
    Color color;
    if (iterations == MAX_ITER) {
        color.r = 0;
        color.g = 0;
        color.b = 0;
    } else {
        color.r = (iterations % 256);
        color.g = (iterations * 5 % 256);
        color.b = (iterations * 2 % 256);
    }
    return color;
}

// Function to generate the Mandelbrot fractal
void generateMandelbrot(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = ((double)x / WIDTH) * 3.5 - 2.5; // Map x to the real part
            double imag = ((double)y / HEIGHT) * 2.0 - 1.0; // Map y to the imaginary part

            double a = real;
            double b = imag;
            int iterations = 0;

            while (a * a + b * b < 4 && iterations < MAX_ITER) {
                double tempA = a * a - b * b + real;
                b = 2 * a * b + imag;
                a = tempA;
                iterations++;
            }

            Color color = getColor(iterations);
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

// Function to initialize SDL and create a window
int initSDL(SDL_Window **window, SDL_Renderer **renderer) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 0;
    }

    *window = SDL_CreateWindow("Mandelbrot Fractal", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (*window == NULL) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return 0;
    }

    *renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_ACCELERATED);
    if (*renderer == NULL) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        return 0;
    }

    return 1;
}

// Function to clean up SDL resources
void cleanup(SDL_Window *window, SDL_Renderer *renderer) {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(int argc, char *argv[]) {
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    if (!initSDL(&window, &renderer)) {
        return 1;
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    generateMandelbrot(renderer);
    
    SDL_RenderPresent(renderer);

    // Wait for a few seconds before closing
    SDL_Delay(5000);

    cleanup(window, renderer);
    return 0;
}