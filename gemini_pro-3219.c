//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Cryptic
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define G 6.674e-11      // Gravitational constant
#define M 5.972e24       // Mass of Earth
#define DT 1             // Time step
#define N 100             // Number of particles

typedef struct {
    double x, y, z;      // Position
    double vx, vy, vz;    // Velocity
    double m;            // Mass
} Particle;

Particle particles[N];

void initialize_particles() {
    for (int i = 0; i < N; i++) {
        particles[i].x = (rand() % 1000) - 500;
        particles[i].y = (rand() % 1000) - 500;
        particles[i].z = (rand() % 1000) - 500;
        particles[i].vx = (rand() % 100) - 50;
        particles[i].vy = (rand() % 100) - 50;
        particles[i].vz = (rand() % 100) - 50;
        particles[i].m = (rand() % 100) + 1;
    }
}

void calculate_forces() {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double dz = particles[j].z - particles[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * particles[i].m * particles[j].m / (r * r);
            double fx = f * dx / r;
            double fy = f * dy / r;
            double fz = f * dz / r;
            particles[i].vx += fx * DT / particles[i].m;
            particles[i].vy += fy * DT / particles[i].m;
            particles[i].vz += fz * DT / particles[i].m;
            particles[j].vx -= fx * DT / particles[j].m;
            particles[j].vy -= fy * DT / particles[j].m;
            particles[j].vz -= fz * DT / particles[j].m;
        }
    }
}

void update_positions() {
    for (int i = 0; i < N; i++) {
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

int main() {
    initialize_particles();
    for (int t = 0; t < 1000; t++) {
        calculate_forces();
        update_positions();
    }
    return 0;
}