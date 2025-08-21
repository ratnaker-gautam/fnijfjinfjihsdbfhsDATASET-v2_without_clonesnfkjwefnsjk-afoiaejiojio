//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
double G = 6.67408e-11; // m^3 kg^-1 s^-2

// Structure to represent a particle
typedef struct {
    double mass; // kg
    double x; // m
    double y; // m
    double z; // m
    double vx; // m/s
    double vy; // m/s
    double vz; // m/s
} particle;

// Function to calculate the force between two particles
void calculateForce(particle *p1, particle *p2) {
    // Calculate the distance between the two particles
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the force between the two particles
    double f = G * p1->mass * p2->mass / (r * r);

    // Calculate the direction of the force
    double fx = f * dx / r;
    double fy = f * dy / r;
    double fz = f * dz / r;

    // Apply the force to the first particle
    p1->vx += fx / p1->mass;
    p1->vy += fy / p1->mass;
    p1->vz += fz / p1->mass;

    // Apply the force to the second particle
    p2->vx -= fx / p2->mass;
    p2->vy -= fy / p2->mass;
    p2->vz -= fz / p2->mass;
}

// Function to update the position of a particle
void updatePosition(particle *p, double dt) {
    // Update the position of the particle
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

// Main function
int main() {
    // Create an array of particles
    particle particles[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0}, // Sun
        {0.000003003, 0.3871e8, 0.0, 0.0, 0.0, -30000.0, 0.0}, // Mercury
        {0.33e24, 0.72333e8, 0.0, 0.0, 0.0, 24000.0, 0.0}, // Venus
        {5.972e24, 1.0821e9, 0.0, 0.0, 0.0, 29800.0, 0.0}, // Earth
        {0.64171e24, 1.5237e9, 0.0, 0.0, 0.0, 24100.0, 0.0}, // Mars
        {1898.1e24, 2.2794e9, 0.0, 0.0, 0.0, 13400.0, 0.0}, // Jupiter
        {568.46e24, 7.7841e9, 0.0, 0.0, 0.0, 9700.0, 0.0}, // Saturn
        {86.832e24, 1.4335e9, 0.0, 0.0, 0.0, 6800.0, 0.0}, // Uranus
        {102.41e24, 2.8725e9, 0.0, 0.0, 0.0, 5400.0, 0.0} // Neptune
    };

    // Set the time step
    double dt = 86400.0; // s

    // Run the simulation for a number of time steps
    for (int i = 0; i < 10000; i++) {
        // Calculate the force between each pair of particles
        for (int j = 0; j < 9; j++) {
            for (int k = j + 1; k < 9; k++) {
                calculateForce(&particles[j], &particles[k]);
            }
        }

        // Update the position of each particle
        for (int j = 0; j < 9; j++) {
            updatePosition(&particles[j], dt);
        }
    }

    // Print the final positions of the particles
    for (int i = 0; i < 9; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i + 1, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}