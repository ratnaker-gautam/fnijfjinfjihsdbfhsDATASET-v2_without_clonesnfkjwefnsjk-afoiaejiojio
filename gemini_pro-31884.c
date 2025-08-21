//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define the gravitational constant.
#define G 6.674e-11

// Define the mass of the Earth.
#define M 5.972e24

// Define the radius of the Earth.
#define R 6.371e6

// Define the time step.
#define DT 100

// Define the number of particles.
#define N 1000

// Define the particle structure.
typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Particle;

// Initialize the particles.
void initialize_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        particles[i].mass = 1e3;
        particles[i].x = (double)rand() / RAND_MAX * 2 * R - R;
        particles[i].y = (double)rand() / RAND_MAX * 2 * R - R;
        particles[i].z = (double)rand() / RAND_MAX * 2 * R - R;
        particles[i].vx = (double)rand() / RAND_MAX * 100;
        particles[i].vy = (double)rand() / RAND_MAX * 100;
        particles[i].vz = (double)rand() / RAND_MAX * 100;
    }
}

// Update the particles.
void update_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        // Calculate the gravitational force on the particle.
        double fx = 0;
        double fy = 0;
        double fz = 0;
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double dz = particles[j].z - particles[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * particles[i].mass * particles[j].mass / (r * r * r);
            fx += f * dx / r;
            fy += f * dy / r;
            fz += f * dz / r;
        }

        // Update the particle's velocity.
        particles[i].vx += fx * DT / particles[i].mass;
        particles[i].vy += fy * DT / particles[i].mass;
        particles[i].vz += fz * DT / particles[i].mass;

        // Update the particle's position.
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

// Main function.
int main() {
    // Initialize the particles.
    Particle particles[N];
    initialize_particles(particles);

    // Update the particles.
    for (int i = 0; i < 10000; i++) {
        update_particles(particles);
    }

    // Print the particles.
    for (int i = 0; i < N; i++) {
        printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}