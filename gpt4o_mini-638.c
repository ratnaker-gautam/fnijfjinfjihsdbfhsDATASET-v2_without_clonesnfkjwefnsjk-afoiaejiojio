//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

// Define constants for the fractal generation
#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

// Function to color the pixel based on iterations
void setColor(int iteration, unsigned char *r, unsigned char *g, unsigned char *b) {
    if (iteration == MAX_ITER) {
        *r = *g = *b = 0; // Inside the set is black
    } else {
        *r = (iteration % 256);
        *g = (iteration % 128);
        *b = (iteration * 2) % 256; 
    }
}

// Function to generate and render the Mandelbrot fractal
void drawMandelbrot(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;

            double r = real, i = imag;
            int iteration = 0;

            while (iteration < MAX_ITER && (r * r + i * i) < 4.0) {
                double temp_r = r * r - i * i + real;
                i = 2 * r * i + imag;
                r = temp_r;
                iteration++;
            }

            unsigned char red, green, blue;
            setColor(iteration, &red, &green, &blue);
            SDL_SetRenderDrawColor(renderer, red, green, blue, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

// Main loop to initialize SDL and run the application
int main(int argc, char **argv) {
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    // Create window
    window = SDL_CreateWindow("Mandelbrot Fractal", SDL_WINDOWPOS_UNDEFINED, 
                               SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, 0);
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Create renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Could not create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Main rendering loop
    int running = 1;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        // Clear the renderer
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        // Draw the Mandelbrot set
        drawMandelbrot(renderer);
        
        // Present the backbuffer
        SDL_RenderPresent(renderer);
    }

    // Cleanup and exit
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}