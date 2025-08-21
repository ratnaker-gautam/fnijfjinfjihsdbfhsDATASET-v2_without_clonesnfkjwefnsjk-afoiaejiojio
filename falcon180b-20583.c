//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PIXEL_SIZE 4
#define NUM_COLORS 256

SDL_Window *window;
SDL_Renderer *renderer;
SDL_Texture *texture;

unsigned char pixels[SCREEN_WIDTH * SCREEN_HEIGHT * PIXEL_SIZE];
int num_pixels = 0;

void init_sdl() {
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Pixel Art Generator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);
}

void deinit_sdl() {
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void generate_pixels() {
    srand(time(NULL));
    int x, y;
    for (y = 0; y < SCREEN_HEIGHT; y++) {
        for (x = 0; x < SCREEN_WIDTH; x++) {
            int color = rand() % NUM_COLORS;
            int offset = (y * SCREEN_WIDTH + x) * PIXEL_SIZE;
            pixels[offset] = (color >> 16) & 0xFF;
            pixels[offset + 1] = (color >> 8) & 0xFF;
            pixels[offset + 2] = color & 0xFF;
            pixels[offset + 3] = 0xFF;
            num_pixels++;
        }
    }
}

void render_texture() {
    SDL_UpdateTexture(texture, NULL, pixels, SCREEN_WIDTH * PIXEL_SIZE);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
}

int main() {
    init_sdl();
    generate_pixels();
    while (1) {
        render_texture();
    }
    deinit_sdl();
    return 0;
}