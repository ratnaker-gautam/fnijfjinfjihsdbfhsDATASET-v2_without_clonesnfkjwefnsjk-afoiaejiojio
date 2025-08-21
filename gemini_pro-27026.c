//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 1024
#define HEIGHT 768
#define MAX_ITER 256

int main() {
    SDL_Window *window = SDL_CreateWindow("Fractal", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);

    double complex c = 0.;
    double zoom = 1.;
    int x, y;
    while (1) {
        for (y = 0; y < HEIGHT; y++) {
            for (x = 0; x < WIDTH; x++) {
                double complex z = ((4. * x / WIDTH - 2.) + I * (2. * y / HEIGHT - 1.)) / zoom + c;
                int n;
                for (n = 0; n < MAX_ITER && cabs(z) < 2.; n++) {
                    z = z * z + c;
                }
                unsigned char color = (n == MAX_ITER) ? 0 : 255 * n / MAX_ITER;
                Uint32 *pixels;
                SDL_LockTexture(texture, NULL, (void**)&pixels, NULL);
                pixels[y * WIDTH + x] = SDL_MapRGB(SDL_GetWindowSurface(window)->format, color, color, color);
                SDL_UnlockTexture(texture);
            }
        }
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    goto end;
                case SDL_KEYDOWN:
                    switch (event.key.keysym.scancode) {
                        case SDL_SCANCODE_UP:
                            c += I * 0.1 / zoom;
                            break;
                        case SDL_SCANCODE_DOWN:
                            c -= I * 0.1 / zoom;
                            break;
                        case SDL_SCANCODE_LEFT:
                            c -= 0.1 / zoom;
                            break;
                        case SDL_SCANCODE_RIGHT:
                            c += 0.1 / zoom;
                            break;
                        case SDL_SCANCODE_KP_PLUS:
                            zoom *= 0.9;
                            break;
                        case SDL_SCANCODE_KP_MINUS:
                            zoom /= 0.9;
                            break;
                    }
                    break;
            }
        }
    }
end:
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}