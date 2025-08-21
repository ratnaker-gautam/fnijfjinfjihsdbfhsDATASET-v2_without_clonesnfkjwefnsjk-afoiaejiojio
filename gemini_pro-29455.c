//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Particle;

int main() {
    // Create an array of particles
    const int num_particles = 10;
    Particle particles[num_particles];

    // Initialize the particles
    for (int i = 0; i < num_particles; i++) {
        particles[i].mass = 1.0;
        particles[i].x = 0.0;
        particles[i].y = 0.0;
        particles[i].z = 0.0;
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
        particles[i].vz = 0.0;
    }

    // Set the initial conditions
    particles[0].x = 0.0;
    particles[0].y = 0.0;
    particles[0].z = 0.0;
    particles[0].vx = 0.0;
    particles[0].vy = 0.0;
    particles[0].vz = 0.0;

    particles[1].x = 1.0;
    particles[1].y = 0.0;
    particles[1].z = 0.0;
    particles[1].vx = 0.0;
    particles[1].vy = 0.0;
    particles[1].vz = 0.0;

    // Run the simulation
    const double dt = 0.01;
    for (int i = 0; i < 1000; i++) {
        // Calculate the gravitational forces between the particles
        for (int j = 0; j < num_particles; j++) {
            for (int k = j + 1; k < num_particles; k++) {
                double dx = particles[j].x - particles[k].x;
                double dy = particles[j].y - particles[k].y;
                double dz = particles[j].z - particles[k].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * particles[j].mass * particles[k].mass / (r * r);
                particles[j].vx += f * dx / r;
                particles[j].vy += f * dy / r;
                particles[j].vz += f * dz / r;
                particles[k].vx -= f * dx / r;
                particles[k].vy -= f * dy / r;
                particles[k].vz -= f * dz / r;
            }
        }

        // Update the positions and velocities of the particles
        for (int j = 0; j < num_particles; j++) {
            particles[j].x += particles[j].vx * dt;
            particles[j].y += particles[j].vy * dt;
            particles[j].z += particles[j].vz * dt;
        }
    }

    // Print the final positions of the particles
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}