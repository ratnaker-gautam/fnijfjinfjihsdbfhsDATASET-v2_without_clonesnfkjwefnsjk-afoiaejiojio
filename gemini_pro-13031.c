//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.67408e-11

// Define the mass of the Earth
#define M_EARTH 5.972e24

// Define the radius of the Earth
#define R_EARTH 6.371e6

// Define the time step
#define DT 1

// Define the number of particles
#define N 100

// Define the particle structure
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
        p[i].x = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;
        p[i].y = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;
        p[i].z = (double)rand() / RAND_MAX * 2 * R_EARTH - R_EARTH;
        p[i].vx = (double)rand() / RAND_MAX * 200 - 100;
        p[i].vy = (double)rand() / RAND_MAX * 200 - 100;
        p[i].vz = (double)rand() / RAND_MAX * 200 - 100;
        p[i].m = (double)rand() / RAND_MAX * 1000 + 1;
    }
}

// Update the particles
void update_particles(particle *p) {
    for (int i = 0; i < N; i++) {
        // Calculate the force on the particle
        double fx = 0;
        double fy = 0;
        double fz = 0;
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            double dx = p[j].x - p[i].x;
            double dy = p[j].y - p[i].y;
            double dz = p[j].z - p[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * p[i].m * p[j].m / (r * r);
            fx += f * dx / r;
            fy += f * dy / r;
            fz += f * dz / r;
        }
        // Calculate the acceleration on the particle
        double ax = fx / p[i].m;
        double ay = fy / p[i].m;
        double az = fz / p[i].m;
        // Update the velocity of the particle
        p[i].vx += ax * DT;
        p[i].vy += ay * DT;
        p[i].vz += az * DT;
        // Update the position of the particle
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
    // Update the particles
    for (int i = 0; i < 1000; i++) {
        update_particles(p);
    }
    // Print the particles
    for (int i = 0; i < N; i++) {
        printf("%f %f %f\n", p[i].x, p[i].y, p[i].z);
    }
    return 0;
}