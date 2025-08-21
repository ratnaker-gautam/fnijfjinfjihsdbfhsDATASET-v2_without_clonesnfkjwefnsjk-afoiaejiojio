//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant
#define M_earth 5.972e24 // Mass of the Earth
#define R_earth 6.371e6 // Radius of the Earth
#define dt 3600.0 // Time step (1 hour)

// Structure to represent a particle
typedef struct {
    double mass; // Mass of the particle
    double x; // x-coordinate of the particle
    double y; // y-coordinate of the particle
    double z; // z-coordinate of the particle
    double vx; // x-velocity of the particle
    double vy; // y-velocity of the particle
    double vz; // z-velocity of the particle
} particle;

// Function to calculate the gravitational force between two particles
void gravity(particle *p1, particle *p2) {
    double dx = p2->x - p1->x; // Distance between the particles in x-direction
    double dy = p2->y - p1->y; // Distance between the particles in y-direction
    double dz = p2->z - p1->z; // Distance between the particles in z-direction
    double r = sqrt(dx*dx + dy*dy + dz*dz); // Distance between the particles
    double f = G * p1->mass * p2->mass / (r*r); // Gravitational force
    p1->vx += f * dx / r * dt / p1->mass; // Update the velocity of the first particle
    p1->vy += f * dy / r * dt / p1->mass; // Update the velocity of the first particle
    p1->vz += f * dz / r * dt / p1->mass; // Update the velocity of the first particle
    p2->vx -= f * dx / r * dt / p2->mass; // Update the velocity of the second particle
    p2->vy -= f * dy / r * dt / p2->mass; // Update the velocity of the second particle
    p2->vz -= f * dz / r * dt / p2->mass; // Update the velocity of the second particle
}

// Function to update the position of a particle
void update_position(particle *p) {
    p->x += p->vx * dt; // Update the x-coordinate of the particle
    p->y += p->vy * dt; // Update the y-coordinate of the particle
    p->z += p->vz * dt; // Update the z-coordinate of the particle
}

// Function to print the position of a particle
void print_particle(particle *p) {
    printf("Particle: (%.2f, %.2f, %.2f)\n", p->x, p->y, p->z);
}

int main() {
    //srand(time(NULL)); // Initialize the random number generator

    // Create a particle representing the Earth
    particle earth;
    earth.mass = M_earth;
    earth.x = 0.0;
    earth.y = 0.0;
    earth.z = 0.0;
    earth.vx = 0.0;
    earth.vy = 0.0;
    earth.vz = 0.0;

    // Create a particle representing a satellite
    particle satellite;
    satellite.mass = 1000.0; // Mass of the satellite
    satellite.x = R_earth + 100000.0; // Initial x-coordinate of the satellite
    satellite.y = 0.0; // Initial y-coordinate of the satellite
    satellite.z = 0.0; // Initial z-coordinate of the satellite
    satellite.vx = 0.0; // Initial x-velocity of the satellite
    satellite.vy = 1000.0; // Initial y-velocity of the satellite
    satellite.vz = 0.0; // Initial z-velocity of the satellite

    // Run the simulation for a specified number of time steps
    int num_steps = 10000;
    for (int i = 0; i < num_steps; i++) {
        // Calculate the gravitational force between the Earth and the satellite
        gravity(&earth, &satellite);

        // Update the positions of the Earth and the satellite
        update_position(&earth);
        update_position(&satellite);

        // Print the positions of the Earth and the satellite
        print_particle(&earth);
        print_particle(&satellite);
    }

    return 0;
}