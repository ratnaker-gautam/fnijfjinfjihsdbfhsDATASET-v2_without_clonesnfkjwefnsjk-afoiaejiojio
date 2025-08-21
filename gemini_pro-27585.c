//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define DT 1 // Timestep (seconds)
#define N_BODIES 3 // Number of bodies

typedef struct {
    double mass; // Mass (kg)
    double x, y, z; // Position (m)
    double vx, vy, vz; // Velocity (m/s)
} body;

void update_forces(body *bodies, int n_bodies) {
    for (int i = 0; i < n_bodies; i++) {
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
        for (int j = 0; j < n_bodies; j++) {
            if (i == j) continue;
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * bodies[i].mass * bodies[j].mass / (r * r);
            bodies[i].vx += f * dx / r;
            bodies[i].vy += f * dy / r;
            bodies[i].vz += f * dz / r;
        }
    }
}

void update_positions(body *bodies, int n_bodies) {
    for (int i = 0; i < n_bodies; i++) {
        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;
        bodies[i].z += bodies[i].vz * DT;
    }
}

int main() {
    body bodies[] = {
        {1e24, 0, 0, 0, 0, 0, 0}, // Sun
        {5.97e24, 1.5e11, 0, 0, 0, 30000, 0}, // Earth
        {7.34e22, 2.4e11, 0, 0, 0, 12000, 0}, // Moon
    };

    int n_bodies = sizeof(bodies) / sizeof(body);

    for (int i = 0; i < 1000; i++) {
        update_forces(bodies, n_bodies);
        update_positions(bodies, n_bodies);
    }

    for (int i = 0; i < n_bodies; i++) {
        printf("Body %d: (%.2f, %.2f, %.2f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    return 0;
}