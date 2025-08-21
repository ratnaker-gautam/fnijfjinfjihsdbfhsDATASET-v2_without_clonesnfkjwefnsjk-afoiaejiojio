//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Body;

int main() {
    // Set up the simulation parameters
    int numBodies = 100;
    double dt = 0.001; // Time step
    double t = 0.0; // Time

    // Create an array of bodies
    Body bodies[numBodies];

    // Initialize the bodies
    for (int i = 0; i < numBodies; i++) {
        bodies[i].mass = 1.0;
        bodies[i].x = rand() % 100;
        bodies[i].y = rand() % 100;
        bodies[i].vx = 0.0;
        bodies[i].vy = 0.0;
    }

    // Run the simulation
    while (t < 10.0) {
        // Calculate the gravitational forces between all pairs of bodies
        for (int i = 0; i < numBodies; i++) {
            for (int j = i + 1; j < numBodies; j++) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double r = sqrt(dx * dx + dy * dy);
                double force = G * bodies[i].mass * bodies[j].mass / (r * r);
                bodies[i].vx += force * dx / r * dt;
                bodies[i].vy += force * dy / r * dt;
                bodies[j].vx -= force * dx / r * dt;
                bodies[j].vy -= force * dy / r * dt;
            }
        }

        // Update the positions and velocities of the bodies
        for (int i = 0; i < numBodies; i++) {
            bodies[i].x += bodies[i].vx * dt;
            bodies[i].y += bodies[i].vy * dt;
        }

        // Print the positions of the bodies
        for (int i = 0; i < numBodies; i++) {
            printf("%f %f\n", bodies[i].x, bodies[i].y);
        }

        // Increment the time
        t += dt;
    }

    return 0;
}