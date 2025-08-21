//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <SDL2/SDL.h>

#define WIDTH 800
#define HEIGHT 600

// The gravitational constant
#define G 6.674e-11

// The mass of the Earth
#define EARTH_MASS 5.972e24

// The mass of the Moon
#define MOON_MASS 7.348e22

// The radius of the Earth
#define EARTH_RADIUS 6.371e6

// The radius of the Moon
#define MOON_RADIUS 1.737e6

// The time step
#define DT 100

// The number of planets
#define NUM_PLANETS 100

typedef struct {
    double x, y; // The position of the planet
    double vx, vy; // The velocity of the planet
    double mass; // The mass of the planet
    double radius; // The radius of the planet
} Planet;

Planet planets[NUM_PLANETS];

void initPlanets() {
    // Initialize the planets
    srand(time(NULL));
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x = (double)rand() / (double)RAND_MAX * WIDTH;
        planets[i].y = (double)rand() / (double)RAND_MAX * HEIGHT;
        planets[i].vx = (double)rand() / (double)RAND_MAX * 100 - 50;
        planets[i].vy = (double)rand() / (double)RAND_MAX * 100 - 50;
        planets[i].mass = (double)rand() / (double)RAND_MAX * 1000000 + 1000000;
        planets[i].radius = (double)rand() / (double)RAND_MAX * 100 + 100;
    }
}

void updatePlanets() {
    // Update the positions and velocities of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate the acceleration of the planet
        double ax = 0, ay = 0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) continue;
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double force = G * planets[i].mass * planets[j].mass / (r * r);
            ax += force * dx / r;
            ay += force * dy / r;
        }

        // Update the velocity of the planet
        planets[i].vx += ax * DT;
        planets[i].vy += ay * DT;

        // Update the position of the planet
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
    }
}

void drawPlanets(SDL_Renderer *renderer) {
    // Draw the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &(SDL_Rect){ planets[i].x - planets[i].radius, planets[i].y - planets[i].radius, planets[i].radius * 2, planets[i].radius * 2 });
    }
}

int main(int argc, char *argv[]) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("Error: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // Create a window
    SDL_Window *window = SDL_CreateWindow("Planet Gravity Simulation", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    if (window == NULL) {
        printf("Error: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Create a renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL) {
        printf("Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    // Initialize the planets
    initPlanets();

    // The main loop
    int running = 1;
    while (running) {
        // Handle events
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        // Update the planets
        updatePlanets();

        // Draw the planets
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        drawPlanets(renderer);
        SDL_RenderPresent(renderer);
    }

    // Destroy the renderer
    SDL_DestroyRenderer(renderer);

    // Destroy the window
    SDL_DestroyWindow(window);

    // Quit SDL
    SDL_Quit();

    return EXIT_SUCCESS;
}