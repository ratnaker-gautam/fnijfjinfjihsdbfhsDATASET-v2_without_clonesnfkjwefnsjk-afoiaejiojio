//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11

typedef struct Particle {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Particle;

void calculate_forces(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        for (int j = i; j < num_particles; j++) {
            if (i != j) {
                Particle *particle_i = &particles[i];
                Particle *particle_j = &particles[j];

                double dx = particle_i->x - particle_j->x;
                double dy = particle_i->y - particle_j->y;
                double dz = particle_i->z - particle_j->z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * particle_i->mass * particle_j->mass / distance * distance;

                double ax_force = force * dx / particle_i->mass;
                double ay_force = force * dy / particle_i->mass;
                double az_force = force * dz / particle_i->mass;

                particle_i->vx += ax_force * particle_j->mass;
                particle_i->vy += ay_force * particle_j->mass;
                particle_i->vz += az_force * particle_j->mass;
            }
        }
    }
}

int main() {
    int num_particles = 10;
    Particle particles[num_particles];

    // Initialize particles
    for (int i = 0; i < num_particles; i++) {
        particles[i].mass = 1.0;
        particles[i].x = i * 2.0;
        particles[i].y = i * 2.0;
        particles[i].z = i * 2.0;
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
        particles[i].vz = 0.0;
    }

    // Calculate forces
    calculate_forces(particles, num_particles);

    // Simulate motion
    for (int t = 0; t < 100; t++) {
        // Update positions and velocities
        for (int i = 0; i < num_particles; i++) {
            particles[i].x += particles[i].vx * t;
            particles[i].y += particles[i].vy * t;
            particles[i].z += particles[i].vz * t;
        }

        // Calculate forces again
        calculate_forces(particles, num_particles);
    }

    // Print final positions
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}