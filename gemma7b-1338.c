//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: innovative
#include <stdio.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct CelestialBody {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialBody;

int main() {
    // Define a group of celestial bodies
    CelestialBody bodies[] = {
        {1e3, 0, 0, 0, 1, 0, 0},
        {2e3, 1, 0, 0, 0, 1, 0},
        {3e3, 0, 1, 0, 0, 0, 1}
    };

    // Calculate the force of gravity between each pair of bodies
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 3; j++) {
            double dx = bodies[i].x - bodies[j].x;
            double dy = bodies[i].y - bodies[j].y;
            double dz = bodies[i].z - bodies[j].z;

            double distance = sqrt(dx * dx + dy * dy + dz * dz);

            double force = G * bodies[i].mass * bodies[j].mass / distance * distance;

            // Apply the force to each body
            bodies[i].vx += force * dx / bodies[i].mass;
            bodies[i].vy += force * dy / bodies[i].mass;
            bodies[i].vz += force * dz / bodies[i].mass;

            bodies[j].vx -= force * dx / bodies[j].mass;
            bodies[j].vy -= force * dy / bodies[j].mass;
            bodies[j].vz -= force * dz / bodies[j].mass;
        }
    }

    // Simulate the motion of the bodies
    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < 3; i++) {
            bodies[i].x += bodies[i].vx * t / 1000;
            bodies[i].y += bodies[i].vy * t / 1000;
            bodies[i].z += bodies[i].vz * t / 1000;
        }
    }

    // Print the final positions of the bodies
    for (int i = 0; i < 3; i++) {
        printf("Body %d: (%.2f, %.2f, %.2f)\n", i + 1, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    return 0;
}