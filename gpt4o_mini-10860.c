//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define GRAVITY       9.81 // Acceleration due to gravity (m/s^2)
#define TIME_STEP     0.1   // Time step for simulation (seconds)
#define NUM_ITERATIONS 500   // Number of iterations to simulate

typedef struct {
    double position; // m
    double velocity; // m/s
} Particle;

void initialize_particle(Particle* particle, double initial_position, double initial_velocity) {
    particle->position = initial_position;
    particle->velocity = initial_velocity;
}

void update_particle(Particle* particle) {
    // Update velocity due to gravity
    particle->velocity -= GRAVITY * TIME_STEP;
    
    // Update position based on velocity
    particle->position += particle->velocity * TIME_STEP;

    // Check for ground collision
    if (particle->position < 0) {
        particle->position = 0;
        particle->velocity = -0.8 * particle->velocity; // Bounce with some energy loss
    }
}

void print_particle_state(int iteration, Particle* particle) {
    printf("Iteration: %3d | Position: %.2f m | Velocity: %.2f m/s\n", 
            iteration, particle->position, particle->velocity);
}

int main(void) {
    Particle particle;
    initialize_particle(&particle, 100.0, 0.0); // Start at 100 m in height, no initial velocity

    printf("Starting Physics Simulation:\n");
    printf("Initial State: Position = %.2f m, Velocity = %.2f m/s\n", particle.position, particle.velocity);
    printf("Press Ctrl+C to exit the simulation at any time.\n\n");

    for (int iteration = 0; iteration < NUM_ITERATIONS; iteration++) {
        update_particle(&particle);
        print_particle_state(iteration, &particle);
        
        // Sleep for a moment to simulate real-time updates
        usleep(100000); // 100 ms
    }

    printf("\nSimulation complete.\n");
    return 0;
}