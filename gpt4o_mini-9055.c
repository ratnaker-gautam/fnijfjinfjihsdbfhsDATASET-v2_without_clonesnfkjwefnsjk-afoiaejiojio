//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 256

// Color structure inspired by surreal and flowing forms
typedef struct {
    uint8_t r, g, b;
} Color;

// Function to map complex number to the Mandelbrot set
int mandelbrot(double real, double imag) {
    double cReal = real;
    double cImag = imag;
    int n;

    for (n = 0; n < MAX_ITER; n++) {
        double r2 = real * real;
        double i2 = imag * imag;

        if (r2 + i2 > 4.0) break;
        
        imag = 2 * real * imag + cImag;
        real = r2 - i2 + cReal;
    }
    
    return n;
}

// Create a perturbing color scheme for visual exploration
Color generateColor(int iteration) {
    Color color;
    if (iteration == MAX_ITER) {
        color.r = 0;
        color.g = 0;
        color.b = 0; // inky silence
    } else {
        color.r = (iteration * 9) % 256; 
        color.g = (iteration * 6) % 256; 
        color.b = (iteration * 3) % 256; // a triptych of madness
    }
    return color;
}

// Initialize SDL and create the window
SDL_Window *initSDL(void) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Unable to initialize SDL: %s\n", SDL_GetError());
        exit(1);
    }
    
    SDL_Window *window = SDL_CreateWindow("Surreal Mandelbrot Fractal", 
                                          SDL_WINDOWPOS_CENTERED, 
                                          SDL_WINDOWPOS_CENTERED, 
                                          WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        exit(1);
    }
    
    return window;
}

// Render the fractal into the texture
void renderFractal(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = (x - WIDTH / 2.0) / (WIDTH / 4.0);
            double imag = (y - HEIGHT / 2.0) / (HEIGHT / 4.0);
            int iteration = mandelbrot(real, imag);
            Color color = generateColor(iteration);
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

// Main function to encapsulate the surreal experience
int main(void) {
    SDL_Window *window = initSDL();
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    SDL_Event event;
    int running = 1;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0; // release the demons of desire
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // in the void
        SDL_RenderClear(renderer);
        
        renderFractal(renderer); // paint the ethereal
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0; // the end, yet the beginning
}