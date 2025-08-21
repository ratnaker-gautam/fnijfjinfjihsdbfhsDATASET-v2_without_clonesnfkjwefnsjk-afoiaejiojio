//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct { // Vector
    double x, y, z;
} vector;

typedef struct { // Body
    double mass;
    vector r, v; // Position and velocity
} body;

int main() {
    // Initialize solar system
    body sun = {1e30, {0, 0, 0}, {0, 0, 0}};
    body earth = {5.972e24, {1.5e11, 0, 0}, {0, 2.9e4, 0}};
    body planets[] = {sun, earth};
    int n = sizeof(planets) / sizeof(planets[0]);

    // Time step and simulation time
    double dt = 3600; // 1 hour
    double time = 0;
    double tmax = 1e8; // 100 days

    // Main loop
    while (time < tmax) {
        // Calculate gravitational forces
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                // Distance vector between bodies
                vector r = {planets[j].r.x - planets[i].r.x,
                            planets[j].r.y - planets[i].r.y,
                            planets[j].r.z - planets[i].r.z};
                // Magnitude of distance vector
                double rmag = sqrt(r.x * r.x + r.y * r.y + r.z * r.z);
                // Gravitational force vector
                vector f = {G * planets[i].mass * planets[j].mass * r.x / (rmag * rmag * rmag),
                            G * planets[i].mass * planets[j].mass * r.y / (rmag * rmag * rmag),
                            G * planets[i].mass * planets[j].mass * r.z / (rmag * rmag * rmag)};
                // Apply force to bodies
                planets[i].v.x += f.x * dt / planets[i].mass;
                planets[i].v.y += f.y * dt / planets[i].mass;
                planets[i].v.z += f.z * dt / planets[i].mass;
                planets[j].v.x -= f.x * dt / planets[j].mass;
                planets[j].v.y -= f.y * dt / planets[j].mass;
                planets[j].v.z -= f.z * dt / planets[j].mass;
            }
        }

        // Update positions and time
        for (int i = 0; i < n; i++) {
            planets[i].r.x += planets[i].v.x * dt;
            planets[i].r.y += planets[i].v.y * dt;
            planets[i].r.z += planets[i].v.z * dt;
        }
        time += dt;
    }

    // Print results
    for (int i = 0; i < n; i++) {
        printf("Body %d: (%.2f, %.2f, %.2f)\n", i, planets[i].r.x / 1e11, planets[i].r.y / 1e11, planets[i].r.z / 1e11);
    }

    return 0;
}