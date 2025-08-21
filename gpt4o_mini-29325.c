//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: portable
#include <SDL2/SDL.h>
#include <stdio.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 100

// Function to compute the Mandelbrot set
int mandelbrot(double complex c) {
    double complex z = 0;
    int n;

    for (n = 0; n < MAX_ITER; n++) {
        if (cabs(z) > 2.0) break; // Outside the boundary
        z = z * z + c; // Mandelbrot iteration
    }

    return n; // Return iterations count
}

// Main function
int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO); // Initialize SDL
    SDL_Window* window = SDL_CreateWindow("Mandelbrot Set", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    if (!window || !renderer) {
        printf("Could not create window or renderer: %s\n", SDL_GetError());
        return 1;
    }

    // Render the Mandelbrot fractal
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real = 3.0 * (x - WIDTH / 2) / (WIDTH / 2);
            double imag = 2.0 * (y - HEIGHT / 2) / (HEIGHT / 2);
            double complex c = real + imag * I; // Create the complex number c
            
            int iterations = mandelbrot(c); // Get the number of iterations
            
            // Color mapping
            int r = iterations % 256;  // Red component
            int g = (iterations * 5) % 256; // Green component
            int b = (iterations * 13) % 256; // Blue component
            
            if (iterations == MAX_ITER) {
                r = g = b = 0; // Black for points inside the set
            }

            // Set the pixel color
            SDL_SetRenderDrawColor(renderer, r, g, b, 255);
            SDL_RenderDrawPoint(renderer, x, y); // Draw pixel
        }
    }

    SDL_RenderPresent(renderer); // Present the rendered image

    // Main loop
    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0; // Exit on quit event
            }
        }
    }

    SDL_DestroyRenderer(renderer); // Clean up
    SDL_DestroyWindow(window);
    SDL_Quit(); // Quit SDL
    return 0; // Exit the program
}