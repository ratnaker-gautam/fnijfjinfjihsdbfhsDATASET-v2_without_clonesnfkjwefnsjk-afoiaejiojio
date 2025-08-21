//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67e-11 // Gravitational constant in N m^2 / kg^2
#define DT 0.01 // Time step in seconds

typedef struct {
    double mass; // Mass in kg
    double x, y, z; // Position in m
    double vx, vy, vz; // Velocity in m/s
} Particle;

// Create a particle with the given mass and position.
Particle* create_particle(double mass, double x, double y, double z) {
    Particle* particle = malloc(sizeof(Particle));
    particle->mass = mass;
    particle->x = x;
    particle->y = y;
    particle->z = z;
    particle->vx = 0;
    particle->vy = 0;
    particle->vz = 0;
    return particle;
}

// Free the memory allocated for the particle.
void free_particle(Particle* particle) {
    free(particle);
}

// Update the position and velocity of the particle based on the gravitational force from the other particles.
void update_particle(Particle* particle, Particle* other_particles, int num_particles) {
    double fx = 0, fy = 0, fz = 0; // Forces in the x, y, and z directions
    for (int i = 0; i < num_particles; i++) {
        if (particle == &other_particles[i]) {
            continue;
        }
        double dx = other_particles[i].x - particle->x;
        double dy = other_particles[i].y - particle->y;
        double dz = other_particles[i].z - particle->z;
        double r = sqrt(dx * dx + dy * dy + dz * dz);
        double f = G * particle->mass * other_particles[i].mass / (r * r);
        fx += f * dx / r;
        fy += f * dy / r;
        fz += f * dz / r;
    }
    particle->vx += fx * DT / particle->mass;
    particle->vy += fy * DT / particle->mass;
    particle->vz += fz * DT / particle->mass;
    particle->x += particle->vx * DT;
    particle->y += particle->vy * DT;
    particle->z += particle->vz * DT;
}

// Main function.
int main() {
    // Create a list of particles.
    Particle* particles[5];
    particles[0] = create_particle(1.0, 0.0, 0.0, 0.0);
    particles[1] = create_particle(1.0, 1.0, 0.0, 0.0);
    particles[2] = create_particle(1.0, 0.0, 1.0, 0.0);
    particles[3] = create_particle(1.0, 0.0, 0.0, 1.0);
    particles[4] = create_particle(1.0, 1.0, 1.0, 1.0);

    // Simulate the particles for a period of time.
    for (int i = 0; i < 10000; i++) {
        for (int j = 0; j < 5; j++) {
            update_particle(particles[j], particles, 5);
        }
    }

    // Print the final positions of the particles.
    for (int i = 0; i < 5; i++) {
        printf("Particle %d: (%.2f, %.2f, %.2f)\n", i, particles[i]->x, particles[i]->y, particles[i]->z);
    }

    // Free the memory allocated for the particles.
    for (int i = 0; i < 5; i++) {
        free_particle(particles[i]);
    }

    return 0;
}