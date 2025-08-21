//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PARTICLES 100
#define TIME_STEP 0.01
#define GRAVITY -9.81
#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
    int color;
} Particle;

void initialize(Particle *p) {
    p->x = rand() % WIDTH;
    p->y = rand() % HEIGHT;
    p->vx = (rand() % 200 - 100) / 100.0; // Random velocity x
    p->vy = (rand() % 200 - 100) / 100.0; // Random velocity y
    p->mass = (rand() % 100 + 1); // Random mass
    p->color = rand() % 256; // Random color for demonstration
}

void update(Particle *p) {
    p->vy += GRAVITY * TIME_STEP; // Apply gravity
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Wall collision
    if (p->x < 0 || p->x > WIDTH) {
        p->vx = -p->vx; // Reverse x velocity
    }
    if (p->y < 0 || p->y > HEIGHT) {
        p->vy = -p->vy; // Reverse y velocity
        if (p->y < 0) p->y = 0; // Reset position if below
        if (p->y > HEIGHT) p->y = HEIGHT; // Reset position if above
    }
}

void print_particle_info(Particle *p, int index) {
    printf("Particle %d: Position(%.2f, %.2f) Velocity(%.2f, %.2f) Mass(%.2f) Color(%d)\n",
      index, p->x, p->y, p->vx, p->vy, p->mass, p->color);
}

void simulate(Particle *particles, int iterations) {
    for (int step = 0; step < iterations; step++) {
        for (int i = 0; i < NUM_PARTICLES; i++) {
            update(&particles[i]);
            print_particle_info(&particles[i], i);
        }
        printf("Simulation step %d completed.\n", step);
        usleep(10000); // Sleep to slow down the simulation
    }
}

int main() {
    srand(time(NULL));
    Particle particles[NUM_PARTICLES];

    for (int i = 0; i < NUM_PARTICLES; i++) {
        initialize(&particles[i]);
    }

    int iterations = 100; // Total simulation steps
    simulate(particles, iterations);

    return 0;
}