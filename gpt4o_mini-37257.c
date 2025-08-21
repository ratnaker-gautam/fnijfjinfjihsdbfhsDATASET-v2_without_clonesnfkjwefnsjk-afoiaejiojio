//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <SDL2/SDL.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PARTICLES 100
#define REST_LENGTH 50.0
#define K 0.05 // Spring constant
#define TIME_STEP 0.1

typedef struct {
    float x, y;
    float vx, vy;
} Particle;

void init_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = ((rand() % 100) / 100.0f) - 0.5f;
        particles[i].vy = ((rand() % 100) / 100.0f) - 0.5f;
    }
}

void update_particles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Bounce off the walls
        if (particles[i].x <= 0 || particles[i].x >= WIDTH) {
            particles[i].vx = -particles[i].vx;
        }
        if (particles[i].y <= 0 || particles[i].y >= HEIGHT) {
            particles[i].vy = -particles[i].vy;
        }
    }

    for (int i = 0; i < NUM_PARTICLES; i++) {
        for (int j = i + 1; j < NUM_PARTICLES; j++) {
            float dx = particles[j].x - particles[i].x;
            float dy = particles[j].y - particles[i].y;
            float distance = sqrt(dx * dx + dy * dy);
            float force = K * (REST_LENGTH - distance);

            if (distance < REST_LENGTH) { // Apply spring force
                float fx = force * (dx / distance);
                float fy = force * (dy / distance);
                particles[i].vx += fx * TIME_STEP / 2;
                particles[i].vy += fy * TIME_STEP / 2;
                particles[j].vx -= fx * TIME_STEP / 2;
                particles[j].vy -= fy * TIME_STEP / 2;
            }
        }
    }
}

void draw_particles(SDL_Renderer *renderer, Particle *particles) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    for (int i = 0; i < NUM_PARTICLES; i++) {
        SDL_RenderDrawPoint(renderer, (int)particles[i].x, (int)particles[i].y);
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    
    SDL_Window *window = SDL_CreateWindow("Particle Simulation",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          WIDTH, HEIGHT,
                                          0);
    
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    Particle *particles = (Particle*)malloc(NUM_PARTICLES * sizeof(Particle));
    if (!particles) {
        fprintf(stderr, "Failed to allocate memory for particles.\n");
        return 1;
    }

    init_particles(particles);
    
    int running = 1;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        update_particles(particles);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        draw_particles(renderer, particles);

        SDL_RenderPresent(renderer);

        SDL_Delay(16); // Roughly 60 frames per second
    }

    free(particles);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}