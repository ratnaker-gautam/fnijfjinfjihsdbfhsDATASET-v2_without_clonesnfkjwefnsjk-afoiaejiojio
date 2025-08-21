//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth (in kilograms)
#define EARTH_MASS 5.972e24

// Define the radius of the Earth (in meters)
#define EARTH_RADIUS 6.371e6

// Define the timestep (in seconds)
#define DT 1.0

// Define the number of particles
#define NUM_PARTICLES 1000

// Define the particle data structure
typedef struct {
    double x;            // X-coordinate (in meters)
    double y;            // Y-coordinate (in meters)
    double z;            // Z-coordinate (in meters)
    double vx;           // X-velocity (in meters per second)
    double vy;           // Y-velocity (in meters per second)
    double vz;           // Z-velocity (in meters per second)
    double m;            // Mass (in kilograms)
} particle;

// Create an array of particles
particle particles[NUM_PARTICLES];

// Initialize the particles
void init_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        // Randomize the particle's position
        particles[i].x = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].y = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        particles[i].z = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;

        // Randomize the particle's velocity
        particles[i].vx = (rand() / (RAND_MAX + 1.0)) * 100;
        particles[i].vy = (rand() / (RAND_MAX + 1.0)) * 100;
        particles[i].vz = (rand() / (RAND_MAX + 1.0)) * 100;

        // Set the particle's mass
        particles[i].m = 1000;
    }
}

// Update the particles' positions and velocities
void update_particles() {
    // Calculate the gravitational force between each pair of particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
        for (int j = i + 1; j < NUM_PARTICLES; j++) {
            // Calculate the distance between the two particles
            double dx = particles[i].x - particles[j].x;
            double dy = particles[i].y - particles[j].y;
            double dz = particles[i].z - particles[j].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the gravitational force between the two particles
            double f = G * particles[i].m * particles[j].m / (r * r);

            // Calculate the acceleration of the two particles
            double ax = f * dx / r;
            double ay = f * dy / r;
            double az = f * dz / r;

            // Update the velocity of the two particles
            particles[i].vx += ax * DT;
            particles[i].vy += ay * DT;
            particles[i].vz += az * DT;
            particles[j].vx -= ax * DT;
            particles[j].vy -= ay * DT;
            particles[j].vz -= az * DT;
        }
    }

    // Update the position of the particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

// Main function
int main() {
    // Initialize the particles
    init_particles();

    // Update the particles' positions and velocities
    for (int i = 0; i < 1000; i++) {
        update_particles();
    }

    // Print the particles' positions and velocities
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: x = %f, y = %f, z = %f, vx = %f, vy = %f, vz = %f\n", i, particles[i].x, particles[i].y, particles[i].z, particles[i].vx, particles[i].vy, particles[i].vz);
    }

    return 0;
}