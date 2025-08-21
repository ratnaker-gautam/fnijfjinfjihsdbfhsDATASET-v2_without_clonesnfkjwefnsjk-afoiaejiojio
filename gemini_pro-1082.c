//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define dt 10.0 // Time step (s)
#define N 100 // Number of particles

typedef struct {
    double x, y, z; // Position (m)
    double vx, vy, vz; // Velocity (m/s)
    double m; // Mass (kg)
} Particle;

void update_velocities(Particle *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = p[j].x - p[i].x;
            double dy = p[j].y - p[i].y;
            double dz = p[j].z - p[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double a = G * p[j].m / (r * r);
            p[i].vx += a * dx / r * dt;
            p[i].vy += a * dy / r * dt;
            p[i].vz += a * dz / r * dt;
            p[j].vx -= a * dx / r * dt;
            p[j].vy -= a * dy / r * dt;
            p[j].vz -= a * dz / r * dt;
        }
    }
}

void update_positions(Particle *p, int n) {
    for (int i = 0; i < n; i++) {
        p[i].x += p[i].vx * dt;
        p[i].y += p[i].vy * dt;
        p[i].z += p[i].vz * dt;
    }
}

int main() {
    // Initialize particles
    Particle p[N];
    for (int i = 0; i < N; i++) {
        p[i].x = (double)rand() / RAND_MAX * 1000.0;
        p[i].y = (double)rand() / RAND_MAX * 1000.0;
        p[i].z = (double)rand() / RAND_MAX * 1000.0;
        p[i].vx = (double)rand() / RAND_MAX * 100.0;
        p[i].vy = (double)rand() / RAND_MAX * 100.0;
        p[i].vz = (double)rand() / RAND_MAX * 100.0;
        p[i].m = (double)rand() / RAND_MAX * 1000.0;
    }

    // Update velocities and positions
    for (int t = 0; t < 10000; t++) {
        update_velocities(p, N);
        update_positions(p, N);
    }

    // Output results
    for (int i = 0; i < N; i++) {
        printf("%f %f %f\n", p[i].x, p[i].y, p[i].z);
    }

    return 0;
}