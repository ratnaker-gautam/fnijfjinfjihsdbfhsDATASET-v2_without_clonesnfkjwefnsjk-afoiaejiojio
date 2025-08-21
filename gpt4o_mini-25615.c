//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000

// Function to compute the Mandelbrot set
int mandelbrot(double complex c) {
    double complex z = 0;
    int n;
    for (n = 0; n < MAX_ITERATIONS; n++) {
        z = z * z + c;
        if (cabs(z) > 2.0) {
            break;
        }
    }
    return n;
}

// Function to set the pixel color based on the number of iterations
Uint32 color(int iterations) {
    if (iterations == MAX_ITERATIONS) {
        return SDL_MapRGB(SDL_AllocFormat(SDL_PIXELFORMAT_RGBA8888), 0, 0, 0); // Black for the set
    }
    int r = (iterations % 256) * 9;
    int g = (iterations % 256) * 6;
    int b = (iterations % 256) * 3;
    return SDL_MapRGB(SDL_AllocFormat(SDL_PIXELFORMAT_RGBA8888), r, g, b);
}

// Main function
int main() {
    SDL_Init(SDL_INIT_VIDEO);
    
    SDL_Window *window = SDL_CreateWindow("Mandelbrot Set",
                                            SDL_WINDOWPOS_UNDEFINED,
                                            SDL_WINDOWPOS_UNDEFINED,
                                            WIDTH, HEIGHT, 0);
    
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STATIC, WIDTH, HEIGHT);
    
    Uint32 pixels[WIDTH * HEIGHT];

    // Filling the pixels array with colors based on the Mandelbrot computations
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH; // Scale to the real part
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT; // Scale to the imaginary part
            double complex c = real + imag * I; // Complex number
            int iterations = mandelbrot(c);
            pixels[y * WIDTH + x] = color(iterations);
        }
    }

    // Updating the texture and rendering
    SDL_UpdateTexture(texture, NULL, pixels, WIDTH * sizeof(Uint32));
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);

    // Wait for 5 seconds before destroying the window
    SDL_Delay(5000);

    // Cleanup
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}