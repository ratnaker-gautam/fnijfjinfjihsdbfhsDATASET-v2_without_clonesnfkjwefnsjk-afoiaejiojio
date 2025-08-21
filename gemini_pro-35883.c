//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M_EARTH 5.972e24

// Define the radius of the Earth
#define R_EARTH 6.371e6

// Define the time step
#define DT 1000

// Declare the structure of a particle
typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} particle;

// Initialize the simulation
void init_simulation(particle *particles, int n_particles) {
    // Set the mass of each particle
    for (int i = 0; i < n_particles; i++) {
        particles[i].mass = 1.0;
    }

    // Set the initial position and velocity of each particle
    particles[0].x = 0.0;
    particles[0].y = 0.0;
    particles[0].vx = 0.0;
    particles[0].vy = 0.0;

    for (int i = 1; i < n_particles; i++) {
        particles[i].x = (double)rand() / RAND_MAX * 2.0 * R_EARTH;
        particles[i].y = (double)rand() / RAND_MAX * 2.0 * R_EARTH;
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
    }
}

// Update the simulation
void update_simulation(particle *particles, int n_particles) {
    // Calculate the force on each particle
    for (int i = 0; i < n_particles; i++) {
        for (int j = i + 1; j < n_particles; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double r = sqrt(dx * dx + dy * dy);

            double f = G * particles[i].mass * particles[j].mass / (r * r);

            particles[i].vx += f * dx / r * DT;
            particles[i].vy += f * dy / r * DT;

            particles[j].vx -= f * dx / r * DT;
            particles[j].vy -= f * dy / r * DT;
        }
    }

    // Update the position and velocity of each particle
    for (int i = 0; i < n_particles; i++) {
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
    }
}

// Draw the simulation
void draw_simulation(particle *particles, int n_particles) {
    // Clear the screen
    system("clear");

    // Draw the particles
    for (int i = 0; i < n_particles; i++) {
        printf("o");
    }

    // Refresh the screen
    fflush(stdout);
}

// Main function
int main() {
    // Initialize the simulation
    int n_particles = 100;
    particle particles[n_particles];
    init_simulation(particles, n_particles);

    // Run the simulation
    for (int i = 0; i < 10000; i++) {
        update_simulation(particles, n_particles);
        draw_simulation(particles, n_particles);
    }

    return 0;
}