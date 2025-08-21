//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: surrealist
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 800
#define PIXEL_SIZE 10
#define NUM_PIXELS_X (WINDOW_WIDTH / PIXEL_SIZE)
#define NUM_PIXELS_Y (WINDOW_HEIGHT / PIXEL_SIZE)

void setPixel(SDL_Renderer *renderer, int x, int y, SDL_Color color) {
    SDL_Rect pixel = { x * PIXEL_SIZE, y * PIXEL_SIZE, PIXEL_SIZE, PIXEL_SIZE };
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
    SDL_RenderFillRect(renderer, &pixel);
}

SDL_Color randomColor() {
    SDL_Color color;
    color.r = rand() % 256;
    color.g = rand() % 256;
    color.b = rand() % 256;
    return color;
}

void drawSurrealArt(SDL_Renderer *renderer) {
    for (int x = 0; x < NUM_PIXELS_X; x++) {
        for (int y = 0; y < NUM_PIXELS_Y; y++) {
            if (rand() % 100 < 50) {
                SDL_Color color = randomColor();
                setPixel(renderer, x, y, color);
            }
            // Fluid shapes
            if (x % 3 == 0 && y % 5 == 0) {
                SDL_Color fluidColor = { 0, 0, 255, 255 };
                setPixel(renderer, x, y, fluidColor);
            }
            // Eye shapes (for surrealism)
            if ((x + y) % 13 == 0) {
                SDL_Color eyeColor = { 255, 255, 255, 255 };
                setPixel(renderer, x, y, eyeColor);
                setPixel(renderer, x + 1, y, (SDL_Color){ 0, 0, 0, 255 });
                setPixel(renderer, x, y + 1, (SDL_Color){ 0, 0, 0, 255 });
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Surrealist Pixel Art Generator", 
                                          SDL_WINDOWPOS_UNDEFINED, 
                                          SDL_WINDOWPOS_UNDEFINED, 
                                          WINDOW_WIDTH, 
                                          WINDOW_HEIGHT, 
                                          SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    srand(time(NULL));  // Seed for random color generation

    // Drawing loop
    SDL_Event e;
    int quit = 0;
    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) quit = 1;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Clear the screen to black
        SDL_RenderClear(renderer);

        drawSurrealArt(renderer);
        SDL_RenderPresent(renderer);
    }

    // Clean up
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}