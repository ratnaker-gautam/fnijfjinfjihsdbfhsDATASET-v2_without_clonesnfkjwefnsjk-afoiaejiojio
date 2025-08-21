//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass and radius of the Earth
#define EARTH_MASS 5.972e24 // kg
#define EARTH_RADIUS 6.371e6 // m

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the time step
#define DT 1 // s

// Define the number of particles
#define N 1000

// Define the particle data structure
typedef struct {
    double x, y, z; // Position (m)
    double vx, vy, vz; // Velocity (m/s)
    double m; // Mass (kg)
} Particle;

// Initialize the particles
void initialize_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        // Generate random positions within a sphere of radius 100,000 km
        particles[i].x = (200000.0 * (rand() / (RAND_MAX + 1.0)) - 100000.0);
        particles[i].y = (200000.0 * (rand() / (RAND_MAX + 1.0)) - 100000.0);
        particles[i].z = (200000.0 * (rand() / (RAND_MAX + 1.0)) - 100000.0);

        // Generate random velocities within a range of -100 to 100 m/s
        particles[i].vx = (200.0 * (rand() / (RAND_MAX + 1.0)) - 100.0);
        particles[i].vy = (200.0 * (rand() / (RAND_MAX + 1.0)) - 100.0);
        particles[i].vz = (200.0 * (rand() / (RAND_MAX + 1.0)) - 100.0);

        // Set the mass of each particle to 1 kg
        particles[i].m = 1.0;
    }
}

// Calculate the gravitational force between two particles
void calculate_force(Particle *particle1, Particle *particle2, double *fx, double *fy, double *fz) {
    // Calculate the distance between the particles
    double dx = particle2->x - particle1->x;
    double dy = particle2->y - particle1->y;
    double dz = particle2->z - particle1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the force
    *fx = G * particle1->m * particle2->m * dx / (r * r * r);
    *fy = G * particle1->m * particle2->m * dy / (r * r * r);
    *fz = G * particle1->m * particle2->m * dz / (r * r * r);
}

// Update the velocities and positions of the particles
void update_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        // Calculate the net force on the particle
        double fx = 0.0, fy = 0.0, fz = 0.0;
        for (int j = 0; j < N; j++) {
            if (i != j) {
                calculate_force(&particles[i], &particles[j], &fx, &fy, &fz);
            }
        }

        // Update the velocity of the particle
        particles[i].vx += fx / particles[i].m * DT;
        particles[i].vy += fy / particles[i].m * DT;
        particles[i].vz += fz / particles[i].m * DT;

        // Update the position of the particle
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

// Main function
int main() {
    // Initialize the particles
    Particle particles[N];
    initialize_particles(particles);

    // Simulate the particles for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        // Update the velocities and positions of the particles
        update_particles(particles);
    }

    return 0;
}