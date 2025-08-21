//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: grateful
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67408e-11 // Gravitational constant
#define DT 0.001 // Time step

typedef struct {
    double mass; // Mass of the body
    double x, y, z; // Position of the body
    double vx, vy, vz; // Velocity of the body
} Body;

int main() {
    // Create a system of N bodies
    int N = 10;
    Body bodies[N];
    for (int i = 0; i < N; i++) {
        bodies[i].mass = 1.0; // Set the mass of each body to 1
        bodies[i].x = (double)rand() / (double)RAND_MAX; // Randomize the initial position of each body
        bodies[i].y = (double)rand() / (double)RAND_MAX;
        bodies[i].z = (double)rand() / (double)RAND_MAX;
        bodies[i].vx = 0.0; // Set the initial velocity of each body to 0
        bodies[i].vy = 0.0;
        bodies[i].vz = 0.0;
    }

    // Simulate the system for T time steps
    double T = 100.0;
    for (double t = 0.0; t < T; t += DT) {
        // Calculate the acceleration of each body
        for (int i = 0; i < N; i++) {
            double ax = 0.0, ay = 0.0, az = 0.0;
            for (int j = 0; j < N; j++) {
                if (i == j) continue; // Skip self-interaction
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                ax += G * bodies[j].mass * dx / (r*r*r);
                ay += G * bodies[j].mass * dy / (r*r*r);
                az += G * bodies[j].mass * dz / (r*r*r);
            }
            bodies[i].vx += ax * DT;
            bodies[i].vy += ay * DT;
            bodies[i].vz += az * DT;
        }

        // Update the position of each body
        for (int i = 0; i < N; i++) {
            bodies[i].x += bodies[i].vx * DT;
            bodies[i].y += bodies[i].vy * DT;
            bodies[i].z += bodies[i].vz * DT;
        }

        // Print the position of each body
        for (int i = 0; i < N; i++) {
            printf("Body %d: (%.3f, %.3f, %.3f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
        }
    }

    return 0;
}