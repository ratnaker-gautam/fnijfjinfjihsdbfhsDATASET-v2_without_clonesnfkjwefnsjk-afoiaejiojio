//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Structure to represent a particle
typedef struct {
    double mass; // Mass of the particle
    double x; // X-coordinate of the particle
    double y; // Y-coordinate of the particle
    double z; // Z-coordinate of the particle
    double vx; // X-component of the particle's velocity
    double vy; // Y-component of the particle's velocity
    double vz; // Z-component of the particle's velocity
    double fx; // Force acting on the particle in the X-direction
    double fy; // Force acting on the particle in the Y-direction
    double fz; // Force acting on the particle in the Z-direction
} Particle;

// Function to initialize a particle
void initializeParticle(Particle *particle, double mass, double x, double y, double z, double vx, double vy, double vz) {
    particle->mass = mass;
    particle->x = x;
    particle->y = y;
    particle->z = z;
    particle->vx = vx;
    particle->vy = vy;
    particle->vz = vz;
    particle->fx = 0;
    particle->fy = 0;
    particle->fz = 0;
}

// Function to calculate the force acting on a particle due to gravity
void calculateGravitationalForce(Particle *particle1, Particle *particle2) {
    double dx = particle2->x - particle1->x;
    double dy = particle2->y - particle1->y;
    double dz = particle2->z - particle1->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    double force = G * particle1->mass * particle2->mass / (distance * distance);
    particle1->fx += force * dx / distance;
    particle1->fy += force * dy / distance;
    particle1->fz += force * dz / distance;
}

// Function to update the position and velocity of a particle
void updateParticle(Particle *particle, double dt) {
    // Update the position
    particle->x += particle->vx * dt;
    particle->y += particle->vy * dt;
    particle->z += particle->vz * dt;

    // Update the velocity
    particle->vx += particle->fx / particle->mass * dt;
    particle->vy += particle->fy / particle->mass * dt;
    particle->vz += particle->fz / particle->mass * dt;

    // Reset the forces
    particle->fx = 0;
    particle->fy = 0;
    particle->fz = 0;
}

// Main function
int main() {
    // Create two particles
    Particle particle1;
    initializeParticle(&particle1, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);

    Particle particle2;
    initializeParticle(&particle2, 1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0);

    // Set the time step
    double dt = 0.01;

    // Run the simulation for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        // Calculate the force acting on each particle
        calculateGravitationalForce(&particle1, &particle2);

        // Update the position and velocity of each particle
        updateParticle(&particle1, dt);
        updateParticle(&particle2, dt);
    }

    // Print the final positions of the particles
    printf("Particle 1: (%f, %f, %f)\n", particle1.x, particle1.y, particle1.z);
    printf("Particle 2: (%f, %f, %f)\n", particle2.x, particle2.y, particle2.z);

    return 0;
}