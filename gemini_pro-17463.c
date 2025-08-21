//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N_BODIES 100

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

Body bodies[N_BODIES];

double G = 6.67408e-11; // Gravitational constant

void init_bodies() {
    // Initialize the bodies with random masses, positions, and velocities.
    for (int i = 0; i < N_BODIES; i++) {
        bodies[i].mass = (double)rand() / RAND_MAX;
        bodies[i].x = (double)rand() / RAND_MAX;
        bodies[i].y = (double)rand() / RAND_MAX;
        bodies[i].z = (double)rand() / RAND_MAX;
        bodies[i].vx = (double)rand() / RAND_MAX;
        bodies[i].vy = (double)rand() / RAND_MAX;
        bodies[i].vz = (double)rand() / RAND_MAX;
    }
}

void update_forces() {
    // Calculate the forces acting on each body.
    for (int i = 0; i < N_BODIES; i++) {
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
        for (int j = 0; j < N_BODIES; j++) {
            if (i == j) {
                continue;
            }

            double dx = bodies[i].x - bodies[j].x;
            double dy = bodies[i].y - bodies[j].y;
            double dz = bodies[i].z - bodies[j].z;

            double r = sqrt(dx * dx + dy * dy + dz * dz);
            if (r == 0) {
                continue;
            }

            double f = G * bodies[i].mass * bodies[j].mass / (r * r);

            bodies[i].vx += f * dx / r;
            bodies[i].vy += f * dy / r;
            bodies[i].vz += f * dz / r;
        }
    }
}

void update_positions() {
    // Update the positions of the bodies.
    for (int i = 0; i < N_BODIES; i++) {
        bodies[i].x += bodies[i].vx;
        bodies[i].y += bodies[i].vy;
        bodies[i].z += bodies[i].vz;
    }
}

void print_bodies() {
    // Print the masses, positions, and velocities of the bodies.
    for (int i = 0; i < N_BODIES; i++) {
        printf("Body %d: mass = %.2f, x = %.2f, y = %.2f, z = %.2f, vx = %.2f, vy = %.2f, vz = %.2f\n",
               i, bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].z, bodies[i].vx, bodies[i].vy, bodies[i].vz);
    }
}

int main() {
    // Initialize the bodies.
    init_bodies();

    // Simulate the solar system for 100 time steps.
    for (int i = 0; i < 100; i++) {
        // Update the forces acting on each body.
        update_forces();

        // Update the positions of the bodies.
        update_positions();

        // Print the masses, positions, and velocities of the bodies.
        print_bodies();
    }

    return 0;
}