//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: sophisticated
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
#define DT 1.0

// Define the number of particles
#define N_PARTICLES 1000

// Define the particle structure
typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double m;
} particle;

// Initialize the particles
void initialize_particles(particle *particles, int n_particles) {
    for (int i = 0; i < n_particles; i++) {
        // Set the initial position of the particle
        particles[i].x = (rand() / (double)RAND_MAX - 0.5) * 2.0 * R_EARTH;
        particles[i].y = (rand() / (double)RAND_MAX - 0.5) * 2.0 * R_EARTH;
        particles[i].z = (rand() / (double)RAND_MAX - 0.5) * 2.0 * R_EARTH;

        // Set the initial velocity of the particle
        particles[i].vx = (rand() / (double)RAND_MAX - 0.5) * 100.0;
        particles[i].vy = (rand() / (double)RAND_MAX - 0.5) * 100.0;
        particles[i].vz = (rand() / (double)RAND_MAX - 0.5) * 100.0;

        // Set the mass of the particle
        particles[i].m = 1.0;
    }
}

// Update the particles
void update_particles(particle *particles, int n_particles, double dt) {
    for (int i = 0; i < n_particles; i++) {
        // Calculate the acceleration of the particle
        double ax = 0.0;
        double ay = 0.0;
        double az = 0.0;
        for (int j = 0; j < n_particles; j++) {
            if (i != j) {
                double dx = particles[i].x - particles[j].x;
                double dy = particles[i].y - particles[j].y;
                double dz = particles[i].z - particles[j].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * particles[i].m * particles[j].m / (r * r * r);
                ax += f * dx / r;
                ay += f * dy / r;
                az += f * dz / r;
            }
        }

        // Update the velocity of the particle
        particles[i].vx += ax * dt;
        particles[i].vy += ay * dt;
        particles[i].vz += az * dt;

        // Update the position of the particle
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

// Main function
int main() {
    // Initialize the particles
    particle particles[N_PARTICLES];
    initialize_particles(particles, N_PARTICLES);

    // Update the particles
    for (int i = 0; i < 1000; i++) {
        update_particles(particles, N_PARTICLES, DT);
    }

    // Print the particles
    for (int i = 0; i < N_PARTICLES; i++) {
        printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}