//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL2/SDL.h>

#define N_BODIES 5
#define WIDTH 800
#define HEIGHT 600
#define G 6.674e-11  // Gravitational constant (N m^2 / kg^2)
#define dt 0.01     // Time step (s)

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Body;

Body bodies[N_BODIES];

void init_bodies() {
    bodies[0].mass = 1.989e30;    // Sun
    bodies[0].x = 0;
    bodies[0].y = 0;
    bodies[0].vx = 0;
    bodies[0].vy = 0;

    bodies[1].mass = 5.972e24;    // Earth
    bodies[1].x = 1.5e11;
    bodies[1].y = 0;
    bodies[1].vx = 0;
    bodies[1].vy = 30000;

    bodies[2].mass = 7.348e22;    // Moon
    bodies[2].x = 1.5e11 + 3.844e8;
    bodies[2].y = 0;
    bodies[2].vx = 0;
    bodies[2].vy = 1000;

    bodies[3].mass = 1.899e27;    // Jupiter
    bodies[3].x = 7.785e11;
    bodies[3].y = 0;
    bodies[3].vx = 0;
    bodies[3].vy = 13000;

    bodies[4].mass = 5.685e26;    // Saturn
    bodies[4].x = 1.434e12;
    bodies[4].y = 0;
    bodies[4].vx = 0;
    bodies[4].vy = 9000;
}

void update_forces() {
    for (int i = 0; i < N_BODIES; i++) {
        bodies[i].vx = 0;
        bodies[i].vy = 0;

        for (int j = 0; j < N_BODIES; j++) {
            if (i == j) continue;

            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double r = sqrt(dx*dx + dy*dy);
            double f = G * bodies[i].mass * bodies[j].mass / (r*r);

            bodies[i].vx += f * dx / r;
            bodies[i].vy += f * dy / r;
        }
    }
}

void update_positions() {
    for (int i = 0; i < N_BODIES; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }
}

void draw(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    for (int i = 0; i < N_BODIES; i++) {
        SDL_Rect r = {
            .x = bodies[i].x / 1e10 * WIDTH / 2 + WIDTH / 2,
            .y = bodies[i].y / 1e10 * HEIGHT / 2 + HEIGHT / 2,
            .w = 5,
            .h = 5
        };
        SDL_RenderFillRect(renderer, &r);
    }

    SDL_RenderPresent(renderer);
}

int main(int argc, char **argv) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Error initializing SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Planet Gravity Simulation", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        fprintf(stderr, "Error creating window: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == NULL) {
        fprintf(stderr, "Error creating renderer: %s\n", SDL_GetError());
        return 1;
    }

    init_bodies();

    Uint64 last_time = SDL_GetTicks64();
    while (1) {
        Uint64 current_time = SDL_GetTicks64();
        double elapsed_time = (current_time - last_time) / 1000.0;
        last_time = current_time;

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                goto end;
            }
        }

        update_forces();
        update_positions();
        draw(renderer);

        SDL_Delay(10);
    }

end:
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}