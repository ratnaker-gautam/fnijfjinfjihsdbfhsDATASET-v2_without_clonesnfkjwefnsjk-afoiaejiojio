//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    double r;
    double g;
    double b;
} Color;

Color get_color(int iteration) {
    Color color;
    if (iteration == MAX_ITER) {
        color.r = 0;
        color.g = 0;
        color.b = 0;
    } else {
        color.r = (iteration * 9) % 256;
        color.g = (iteration * 5) % 256;
        color.b = (iteration * 2) % 256;
    }
    return color;
}

void draw_fractal(SDL_Renderer *renderer, double x_min, double x_max, double y_min, double y_max) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double zx = x_min + (x_max - x_min) * x / WIDTH;
            double zy = y_min + (y_max - y_min) * y / HEIGHT;
            double cX = zx;
            double cY = zy;
            int iteration;

            for (iteration = 0; iteration < MAX_ITER; iteration++) {
                double x_temp = zx * zx - zy * zy + cX;
                zy = 2.0 * zx * zy + cY;
                zx = x_temp;

                if ((zx * zx + zy * zy) >= 4.0) {
                    break;
                }
            }

            Color color = get_color(iteration);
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

    SDL_Window *window = SDL_CreateWindow("Fractal Art",
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED,
                                          WIDTH, HEIGHT,
                                          SDL_WINDOW_SHOWN);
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

    double x_min = -2.0;
    double x_max = 1.0;
    double y_min = -1.5;
    double y_max = 1.5;

    draw_fractal(renderer, x_min, x_max, y_min, y_max);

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