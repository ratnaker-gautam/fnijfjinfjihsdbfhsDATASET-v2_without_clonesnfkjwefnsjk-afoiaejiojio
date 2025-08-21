//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: scalable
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

// Define the particle type
typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double m;
} particle;

// Initialize the particles
void init_particles(particle *p) {
    for (int i = 0; i < N; i++) {
        p[i].x = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        p[i].y = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        p[i].z = (rand() / (RAND_MAX + 1.0)) * 2 * EARTH_RADIUS - EARTH_RADIUS;
        p[i].vx = (rand() / (RAND_MAX + 1.0)) * 100;
        p[i].vy = (rand() / (RAND_MAX + 1.0)) * 100;
        p[i].vz = (rand() / (RAND_MAX + 1.0)) * 100;
        p[i].m = (rand() / (RAND_MAX + 1.0)) * 1000;
    }
}

// Calculate the force on a particle
void calc_force(particle *p) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            double dx = p[j].x - p[i].x;
            double dy = p[j].y - p[i].y;
            double dz = p[j].z - p[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * p[i].m * p[j].m / (r * r);
            p[i].vx += f * dx / r * DT;
            p[i].vy += f * dy / r * DT;
            p[i].vz += f * dz / r * DT;
            p[j].vx -= f * dx / r * DT;
            p[j].vy -= f * dy / r * DT;
            p[j].vz -= f * dz / r * DT;
        }
    }
}

// Update the positions of the particles
void update_positions(particle *p) {
    for (int i = 0; i < N; i++) {
        p[i].x += p[i].vx * DT;
        p[i].y += p[i].vy * DT;
        p[i].z += p[i].vz * DT;
    }
}

// Main function
int main() {
    // Initialize the particles
    particle p[N];
    init_particles(p);

    // Calculate the force on each particle
    calc_force(p);

    // Update the positions of the particles
    update_positions(p);

    return 0;
}