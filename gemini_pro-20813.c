//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} particle;

void update_forces(particle *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = p[j].x - p[i].x;
            double dy = p[j].y - p[i].y;
            double dz = p[j].z - p[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * p[i].mass * p[j].mass / (r * r);

            p[i].vx += f * dx / r;
            p[i].vy += f * dy / r;
            p[i].vz += f * dz / r;
            p[j].vx -= f * dx / r;
            p[j].vy -= f * dy / r;
            p[j].vz -= f * dz / r;
        }
    }
}

void update_positions(particle *p, int n, double dt) {
    for (int i = 0; i < n; i++) {
        p[i].x += p[i].vx * dt;
        p[i].y += p[i].vy * dt;
        p[i].z += p[i].vz * dt;
    }
}

int main() {
    // Initialize the particles
    particle p[] = {
        { 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 },
        { 0.1, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0 },
        { 0.01, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0 }
    };
    int n = sizeof(p) / sizeof(p[0]);

    // Set the initial time
    double t = 0.0;

    // Set the time step
    double dt = 0.001;

    // Run the simulation for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        // Update the forces
        update_forces(p, n);

        // Update the positions
        update_positions(p, n, dt);

        // Print the positions of the particles
        for (int j = 0; j < n; j++) {
            printf("Particle %d: (%f, %f, %f)\n", j, p[j].x, p[j].y, p[j].z);
        }

        // Update the time
        t += dt;
    }

    return 0;
}