//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Body;

int main() {
    // Create an array of bodies
    Body bodies[] = {
        {1e30, 0, 0, 0, 0}, // Sun
        {6e24, 1e11, 0, 0, 30e3}, // Mercury
        {6e24, 2e11, 0, 0, 24e3}, // Venus
        {6e24, 3e11, 0, 0, 21e3}, // Earth
        {6e24, 4e11, 0, 0, 18e3}, // Mars
        {2e29, 7e11, 0, 0, 13e3}, // Jupiter
        {2e29, 1e12, 0, 0, 9e3}, // Saturn
        {2e29, 3e12, 0, 0, 6e3}, // Uranus
        {2e29, 5e12, 0, 0, 5e3}, // Neptune
    };

    // Number of bodies
    int n = sizeof(bodies) / sizeof(Body);

    // Time step
    double dt = 3600; // 1 hour

    // Simulation time
    double t = 0;

    // Main simulation loop
    while (t < 86400) { // 1 day
        // Calculate gravitational forces
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                double dx = bodies[i].x - bodies[j].x;
                double dy = bodies[i].y - bodies[j].y;
                double r = sqrt(dx * dx + dy * dy);
                double force = G * bodies[i].mass * bodies[j].mass / r / r;
                double fx = force * dx / r;
                double fy = force * dy / r;
                bodies[i].vx -= fx / bodies[i].mass * dt;
                bodies[i].vy -= fy / bodies[i].mass * dt;
                bodies[j].vx += fx / bodies[j].mass * dt;
                bodies[j].vy += fy / bodies[j].mass * dt;
            }
        }

        // Update positions and velocities
        for (int i = 0; i < n; i++) {
            bodies[i].x += bodies[i].vx * dt;
            bodies[i].y += bodies[i].vy * dt;
        }

        // Update time
        t += dt;

        // Print positions
        for (int i = 0; i < n; i++) {
            printf("%f %f\n", bodies[i].x, bodies[i].y);
        }
        printf("\n");
    }

    return 0;
}