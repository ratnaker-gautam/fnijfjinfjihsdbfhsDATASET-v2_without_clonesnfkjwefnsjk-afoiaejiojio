//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    unsigned char *pixels;
    int startY;
    int endY;
} FractalData;

void* drawFractal(void* arg) {
    FractalData* data = (FractalData*)arg;
    unsigned char *pixels = data->pixels;

    for (int y = data->startY; y < data->endY; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zx, zy, zx2, zy2;
            zx = 1.5 * (x - WIDTH / 2) / (0.5 * WIDTH);
            zy = (y - HEIGHT / 2) / (0.5 * HEIGHT);
            int iteration = 0;

            while (zx * zx + zy * zy < 4.0 && iteration < MAX_ITER) {
                zx2 = zx * zx - zy * zy + zx;
                zy2 = 2.0 * zx * zy + zy;
                zx = zx2;
                zy = zy2;
                iteration++;
            }

            int pixelIndex = (y * WIDTH + x) * 3;
            if (iteration < MAX_ITER) {
                pixels[pixelIndex] = (unsigned char)(iteration * 9 % 256);
                pixels[pixelIndex + 1] = (unsigned char)(iteration * 5 % 256);
                pixels[pixelIndex + 2] = (unsigned char)(iteration * 20 % 256);
            } else {
                pixels[pixelIndex] = 0;
                pixels[pixelIndex + 1] = 0;
                pixels[pixelIndex + 2] = 0;
            }
        }
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    
    SDL_Window *window = SDL_CreateWindow("Mind-Bending Fractal",
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED,
                                          WIDTH, HEIGHT,
                                          SDL_WINDOW_SHOWN);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);
    unsigned char *pixels = (unsigned char*)malloc(WIDTH * HEIGHT * 3);
    
    int numThreads = 8;
    pthread_t threads[numThreads];
    FractalData threadData[numThreads];
    
    int rowsPerThread = HEIGHT / numThreads;
    for (int i = 0; i < numThreads; i++) {
        threadData[i].pixels = pixels;
        threadData[i].startY = i * rowsPerThread;
        threadData[i].endY = (i + 1 == numThreads) ? HEIGHT : (i + 1) * rowsPerThread;
        pthread_create(&threads[i], NULL, drawFractal, &threadData[i]);
    }

    for (int i = 0; i < numThreads; i++) {
        pthread_join(threads[i], NULL);
    }

    SDL_Texture *texture = SDL_CreateTexture(renderer,
        SDL_PIXELFORMAT_RGB24,
        SDL_TEXTUREACCESS_STATIC,
        WIDTH, HEIGHT);
    
    SDL_UpdateTexture(texture, NULL, pixels, WIDTH * 3);
    
    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
    }

    free(pixels);
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}