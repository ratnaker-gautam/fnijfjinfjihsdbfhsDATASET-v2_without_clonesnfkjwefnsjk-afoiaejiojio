//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: synchronous
#include <SDL2/SDL.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PARTICLE_COUNT 100

typedef struct {
    float x, y;         // Particle position
    float vx, vy;      // Particle velocity
} Particle;

void initialize_particle(Particle *p) {
    p->x = rand() % WINDOW_WIDTH;
    p->y = rand() % WINDOW_HEIGHT;
    p->vx = ((rand() % 100) / 50.0f) - 1.0f; // Velocity between -1 and 1
    p->vy = ((rand() % 100) / 50.0f) - 1.0f; // Velocity between -1 and 1
}

void update_particle(Particle *p) {
    p->x += p->vx;
    p->y += p->vy;

    // Bounce off the edges
    if (p->x < 0 || p->x > WINDOW_WIDTH) {
        p->vx = -p->vx; // Reverse velocity on x-axis
        p->x = (p->x < 0) ? 0 : WINDOW_WIDTH; // Keep within window bounds
    }
    if (p->y < 0 || p->y > WINDOW_HEIGHT) {
        p->vy = -p->vy; // Reverse velocity on y-axis
        p->y = (p->y < 0) ? 0 : WINDOW_HEIGHT; // Keep within window bounds
    }
}

void render_particles(SDL_Renderer *renderer, Particle particles[], int count) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // Set draw color to white
    SDL_RenderClear(renderer); // Clear the screen

    for (int i = 0; i < count; i++) {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); // Green particles
        SDL_Rect rect = {particles[i].x, particles[i].y, 5, 5}; // Particle size 5x5
        SDL_RenderFillRect(renderer, &rect); // Draw particle
    }

    SDL_RenderPresent(renderer); // Present the screen
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO); // Initialize SDL

    SDL_Window *window = SDL_CreateWindow("Particle Simulation", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    if (!window) {
        printf("Could not create window: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Could not create renderer: %s\n", SDL_GetError());
        return 1;
    }

    srand(time(NULL)); // Seed random number generator

    Particle particles[PARTICLE_COUNT];
    for (int i = 0; i < PARTICLE_COUNT; i++) {
        initialize_particle(&particles[i]);
    }

    int running = 1;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0; // Exit if window is closed
            }
        }

        for (int i = 0; i < PARTICLE_COUNT; i++) {
            update_particle(&particles[i]); // Update particle positions
        }

        render_particles(renderer, particles, PARTICLE_COUNT); // Render the particles
        SDL_Delay(16); // Delay to control frame rate (approx 60 FPS)
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit(); // Clean up SDL
    return 0;
}