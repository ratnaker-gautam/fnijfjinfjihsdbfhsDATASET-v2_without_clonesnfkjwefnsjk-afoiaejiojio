//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: grateful
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

void drawMandelbrot(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double realPart = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imaginaryPart = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            double cReal = realPart;
            double cImaginary = imaginaryPart;
            int iteration = 0;

            while (iteration < MAX_ITER) {
                double tempReal = realPart * realPart - imaginaryPart * imaginaryPart + cReal;
                double tempImaginary = 2 * realPart * imaginaryPart + cImaginary;
                realPart = tempReal;
                imaginaryPart = tempImaginary;

                if ((realPart * realPart + imaginaryPart * imaginaryPart) >= 4) break;
                iteration++;
            }

            int color = (int)(iteration * 255 / MAX_ITER);
            SDL_SetRenderDrawColor(renderer, color, color, color, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Window *window = SDL_CreateWindow("Mandelbrot Set",
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED,
                                          WIDTH, HEIGHT,
                                          SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    drawMandelbrot(renderer);
    SDL_RenderPresent(renderer);

    printf("Fractal generated with gratitude!\n");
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
    return EXIT_SUCCESS;
}