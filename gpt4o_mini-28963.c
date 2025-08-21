//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PARTICLES 100
#define SIMULATION_STEPS 1000
#define BOX_SIZE 100.0
#define TIME_STEP 0.1

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} Particle;

void initialize_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = (double)(rand() % (int)BOX_SIZE);
        particles[i].y = (double)(rand() % (int)BOX_SIZE);
        particles[i].vx = ((double)rand() / RAND_MAX * 2 - 1);  // Random velocity between -1 and 1
        particles[i].vy = ((double)rand() / RAND_MAX * 2 - 1);  // Random velocity between -1 and 1
    }
}

void update_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;

        // Check for boundary collisions
        if (particles[i].x < 0 || particles[i].x > BOX_SIZE) {
            particles[i].vx = -particles[i].vx;  // Reflect velocity
        }
        if (particles[i].y < 0 || particles[i].y > BOX_SIZE) {
            particles[i].vy = -particles[i].vy;  // Reflect velocity
        }
    }
}

double calculate_average_kinetic_energy(Particle *particles, int num_particles) {
    double total_kinetic_energy = 0.0;
    for (int i = 0; i < num_particles; i++) {
        total_kinetic_energy += 0.5 * (particles[i].vx * particles[i].vx + particles[i].vy * particles[i].vy);
    }
    return total_kinetic_energy / num_particles;
}

void print_particle_positions(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (x: %.2f, y: %.2f) Velocity: (vx: %.2f, vy: %.2f)\n", 
               i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(NULL));
    Particle particles[NUM_PARTICLES];

    initialize_particles(particles, NUM_PARTICLES);
    
    printf("Simulating a 2D gas of %d particles within a box of size %.2f...\n", NUM_PARTICLES, BOX_SIZE);
    
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        update_particles(particles, NUM_PARTICLES);
        
        if (step % 100 == 0) {  // Print status every 100 steps
            printf("Step %d - Average Kinetic Energy: %.2f\n", step, calculate_average_kinetic_energy(particles, NUM_PARTICLES));
            print_particle_positions(particles, NUM_PARTICLES);
        }
    }

    printf("Simulation complete.\n");
    return 0;
}