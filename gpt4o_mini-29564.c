//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: ultraprecise
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define G 9.81  // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.01  // Time step for simulation (s)
#define NUM_PARTICLES 5  // Number of particles to simulate

typedef struct {
    double mass;    // Mass of the particle (kg)
    double x;       // Position in x (m)
    double y;       // Position in y (m)
    double vx;      // Velocity in x (m/s)
    double vy;      // Velocity in y (m/s)
} Particle;

void initialize_particle(Particle *p, double mass, double x, double y, double vx, double vy) {
    p->mass = mass;
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

void update_position(Particle *p) {
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
    
    // Apply gravity
    p->vy -= G * TIME_STEP;  

    // Check for ground collision
    if (p->y < 0) {
        p->y = 0;  // Reset position to ground level
        p->vy *= -0.8;  // Reverse velocity with energy loss
    }
}

void print_particle_state(Particle *p, int step) {
    printf("Step %3d: Position (x, y) = (%.2f, %.2f), Velocity (vx, vy) = (%.2f, %.2f)\n",
           step, p->x, p->y, p->vx, p->vy);
}

int main() {
    Particle particles[NUM_PARTICLES];
    srand(time(NULL));

    // Initialize particles with random properties
    for (int i = 0; i < NUM_PARTICLES; i++) {
        double mass = ((double)(rand() % 100 + 1)) / 10;  // Mass between 0.1 kg and 10 kg
        double x = rand() % 100;  // Random x position
        double y = rand() % 100;  // Random y position
        double vx = ((double)(rand() % 200) - 100) / 10;  // Random horizontal velocity
        double vy = ((double)(rand() % 200) - 100) / 10;  // Random vertical velocity
        initialize_particle(&particles[i], mass, x, y, vx, vy);
    }

    // Run the simulation for a fixed number of steps
    int simulation_steps = 1000;
    for (int step = 0; step < simulation_steps; step++) {
        printf("Simulation Step: %d\n", step);
        for (int i = 0; i < NUM_PARTICLES; i++) {
            update_position(&particles[i]);
            print_particle_state(&particles[i], step);
        }
        usleep(100000);  // Delay to allow observation of the simulation
    }
    return 0;
}