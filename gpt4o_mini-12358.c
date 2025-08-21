//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // For usleep

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define PI 3.14159265
#define TIME_STEP 0.01 // Time step for the simulation (s)
#define MAX_TIME 5.0   // Max time of the simulation (s)
#define NUM_PARTICLES 5

typedef struct {
    double x;        // x position
    double y;        // y position
    double vx;      // x velocity
    double vy;      // y velocity
    double mass;    // mass of the particle
} Particle;

void init_particle(Particle *p, double x, double y, double vx, double vy, double mass) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->mass = mass;
}

void update_particle(Particle *p) {
    // Update velocity due to gravity
    p->vy -= G * TIME_STEP;
    
    // Update position based on current velocity
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Check for collision with the ground
    if (p->y < 0) {
        p->y = 0; // Reset position to the ground level
        p->vy = -p->vy * 0.7; // Bounce back with some energy loss
    }
}

void print_particle(const Particle *p) {
    printf("Particle - Position: (%.2f, %.2f), Velocity: (%.2f, %.2f), Mass: %.2f\n", 
            p->x, p->y, p->vx, p->vy, p->mass);
}

int main() {
    Particle particles[NUM_PARTICLES];
    
    // Initialize particles with random positions and velocities
    for (int i = 0; i < NUM_PARTICLES; i++) {
        double x = rand() % 10;       // Random x position between 0 and 10
        double y = rand() % 10 + 10;  // Random y position above ground (height at least 10)
        double vx = (rand() % 5) - 2;  // Random x velocity between -2 and 2
        double vy = rand() % 5 + 5;    // Random initial vertical velocity between 5 and 10
        double mass = rand() % 5 + 1;   // Random mass between 1 and 5 kg
        
        init_particle(&particles[i], x, y, vx, vy, mass);
    }

    // Run the simulation for MAX_TIME seconds
    double current_time = 0.0;
    while (current_time < MAX_TIME) {
        printf("\nTime: %.2f seconds\n", current_time);
        for (int i = 0; i < NUM_PARTICLES; i++) {
            update_particle(&particles[i]);
            print_particle(&particles[i]);
        }
        
        current_time += TIME_STEP;
        usleep(100000); // Sleep for 0.1 seconds for better visualization
    }

    return 0;
}