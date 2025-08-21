//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 256

// Function to map a pixel position to a complex number
void pixelToComplex(int x, int y, double *real, double *imag) {
    *real = (x - WIDTH / 2.0) * 4.0 / WIDTH; // Scale to [-2, 2]
    *imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT; // Scale to [-2, 2]
}

// Function to calculate the number of iterations for the Mandelbrot set
int mandelbrot(double real, double imag) {
    double r = 0.0, i = 0.0;
    int iter = 0;

    while (iter < MAX_ITER && (r * r + i * i) < 4.0) {
        double temp = r * r - i * i + real;
        i = 2 * r * i + imag;
        r = temp;
        iter++;
    }
    return iter;
}

// Function to generate the Mandelbrot fractal
void generateMandelbrot(SDL_Renderer *renderer) {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double real, imag;
            pixelToComplex(x, y, &real, &imag);
            int iter = mandelbrot(real, imag);
            
            // Color based on the number of iterations
            Uint8 color = iter % 256;
            SDL_SetRenderDrawColor(renderer, color, color, color, 255);
            SDL_RenderDrawPoint(renderer, x, y);
        }
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Mandelbrot Fractal",
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED,
                                          WIDTH, HEIGHT,
                                          0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    SDL_Event event;
    int running = 1;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Clear screen to black
        SDL_RenderClear(renderer);
        
        generateMandelbrot(renderer); // Draw the fractal

        SDL_RenderPresent(renderer); // Show the drawn contents
        SDL_Delay(33); // Frame rate control, approximately 30 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}