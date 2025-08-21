//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define DT 100 // Time step (s)
#define N 100 // Number of particles

typedef struct {
    double m; // Mass (kg)
    double x; // Position (m)
    double y; // Position (m)
    double z; // Position (m)
    double vx; // Velocity (m/s)
    double vy; // Velocity (m/s)
    double vz; // Velocity (m/s)
} particle;

void update_positions(particle *p, int n) {
    for (int i = 0; i < n; i++) {
        p[i].x += p[i].vx * DT;
        p[i].y += p[i].vy * DT;
        p[i].z += p[i].vz * DT;
    }
}

void update_velocities(particle *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = p[j].x - p[i].x;
            double dy = p[j].y - p[i].y;
            double dz = p[j].z - p[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * p[i].m * p[j].m / (r * r);
            p[i].vx += f * dx / p[i].m * DT;
            p[i].vy += f * dy / p[i].m * DT;
            p[i].vz += f * dz / p[i].m * DT;
            p[j].vx -= f * dx / p[j].m * DT;
            p[j].vy -= f * dy / p[j].m * DT;
            p[j].vz -= f * dz / p[j].m * DT;
        }
    }
}

int main() {
    // Create particles
    particle p[N];
    for (int i = 0; i < N; i++) {
        p[i].m = rand() % 1000 + 1; // Random mass (kg)
        p[i].x = rand() % 100000; // Random position (m)
        p[i].y = rand() % 100000; // Random position (m)
        p[i].z = rand() % 100000; // Random position (m)
        p[i].vx = 0; // Initial velocity (m/s)
        p[i].vy = 0; // Initial velocity (m/s)
        p[i].vz = 0; // Initial velocity (m/s)
    }
    
    // Update positions and velocities
    for (int i = 0; i < 1000; i++) {
        update_positions(p, N);
        update_velocities(p, N);
    }
    
    // Print final positions
    for (int i = 0; i < N; i++) {
        printf("%.2f %.2f %.2f\n", p[i].x, p[i].y, p[i].z);
    }
    
    return 0;
}