//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the time step
#define DT 1.0

// Define the number of particles
#define N 1000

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

// Create an array of particles
particle particles[N];

// Initialize the particles
void initialize_particles() {
    for (int i = 0; i < N; i++) {
        // Generate a random position within a sphere of radius 1000
        particles[i].x = (double)rand() / RAND_MAX * 2000.0 - 1000.0;
        particles[i].y = (double)rand() / RAND_MAX * 2000.0 - 1000.0;
        particles[i].z = (double)rand() / RAND_MAX * 2000.0 - 1000.0;

        // Generate a random velocity within a range of -100 to 100
        particles[i].vx = (double)rand() / RAND_MAX * 200.0 - 100.0;
        particles[i].vy = (double)rand() / RAND_MAX * 200.0 - 100.0;
        particles[i].vz = (double)rand() / RAND_MAX * 200.0 - 100.0;

        // Set the mass of the particle to 1
        particles[i].m = 1.0;
    }
}

// Calculate the force between two particles
void calculate_force(particle *p1, particle *p2) {
    // Calculate the distance between the particles
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the force between the particles
    double f = G * p1->m * p2->m / (r * r);

    // Calculate the direction of the force
    double fx = f * dx / r;
    double fy = f * dy / r;
    double fz = f * dz / r;

    // Apply the force to the particles
    p1->vx += fx * DT / p1->m;
    p1->vy += fy * DT / p1->m;
    p1->vz += fz * DT / p1->m;
    p2->vx -= fx * DT / p2->m;
    p2->vy -= fy * DT / p2->m;
    p2->vz -= fz * DT / p2->m;
}

// Update the positions of the particles
void update_positions() {
    for (int i = 0; i < N; i++) {
        // Calculate the acceleration of the particle
        double ax = 0.0;
        double ay = 0.0;
        double az = 0.0;
        for (int j = 0; j < N; j++) {
            if (i != j) {
                calculate_force(&particles[i], &particles[j]);
            }
        }

        // Update the position of the particle
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

// Main function
int main() {
    // Initialize the particles
    initialize_particles();

    // Run the simulation for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        // Update the positions of the particles
        update_positions();

        // Print the positions of the particles
        for (int j = 0; j < N; j++) {
            printf("%f %f %f\n", particles[j].x, particles[j].y, particles[j].z);
        }
    }

    return 0;
}