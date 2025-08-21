//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define NUM_STEPS 1000
#define STEP_SIZE 1.0

typedef struct {
    double x;
    double y;
} Particle;

// Function to initialize particles
void initialize_particles(Particle particles[], int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = 0.0;  // Start all particles at the origin
        particles[i].y = 0.0;
    }
}

// Function to simulate Brownian motion for particles
void simulate_motion(Particle particles[], int num_particles, int num_steps) {
    for (int i = 0; i < num_particles; i++) {
        for (int j = 0; j < num_steps; j++) {
            double angle = ((double)rand() / RAND_MAX) * 2 * M_PI;  // Random angle
            particles[i].x += STEP_SIZE * cos(angle);  // Update x position
            particles[i].y += STEP_SIZE * sin(angle);  // Update y position
        }
    }
}

// Function to calculate statistics: mean and variance of final positions
void calculate_statistics(Particle particles[], int num_particles, double *mean_x, double *mean_y, double *var_x, double *var_y) {
    double total_x = 0.0, total_y = 0.0;
    double sq_total_x = 0.0, sq_total_y = 0.0;

    for (int i = 0; i < num_particles; i++) {
        total_x += particles[i].x;
        total_y += particles[i].y;
        sq_total_x += particles[i].x * particles[i].x;
        sq_total_y += particles[i].y * particles[i].y;
    }

    *mean_x = total_x / num_particles;
    *mean_y = total_y / num_particles;
    
    *var_x = (sq_total_x / num_particles) - (*mean_x * *mean_x);
    *var_y = (sq_total_y / num_particles) - (*mean_y * *mean_y);
}

// Function to print results
void print_results(int num_particles, double mean_x, double mean_y, double var_x, double var_y) {
    printf("Simulation Results for %d Particles:\n", num_particles);
    printf("Mean Position: (%.2f, %.2f)\n", mean_x, mean_y);
    printf("Variance in X: %.2f, Variance in Y: %.2f\n", var_x, var_y);
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    Particle particles[NUM_PARTICLES];
    double mean_x, mean_y, var_x, var_y;

    initialize_particles(particles, NUM_PARTICLES);
    simulate_motion(particles, NUM_PARTICLES, NUM_STEPS);
    calculate_statistics(particles, NUM_PARTICLES, &mean_x, &mean_y, &var_x, &var_y);
    print_results(NUM_PARTICLES, mean_x, mean_y, var_x, var_y);

    return 0;
}