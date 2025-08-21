//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define DT 1000 // Time step in seconds

typedef struct {
    double mass; // Mass in kilograms
    double x; // X-coordinate in meters
    double y; // Y-coordinate in meters
    double vx; // X-velocity in meters per second
    double vy; // Y-velocity in meters per second
} Body;

int main() {
    // Create an array of bodies
    Body bodies[] = {
        {1e24, 0, 0, 0, 0}, // Sun
        {5.972e24, -1.5e11, 0, 0, 1222}, // Earth
        {1.899e27, 0, 3.9e11, 0, -24584} // Jupiter
    };
    const int num_bodies = sizeof(bodies) / sizeof(Body);

    // Simulate the motion of the bodies
    for (int i = 0; i < 100000; i++) {
        // Calculate the gravitational force between each pair of bodies
        for (int j = 0; j < num_bodies - 1; j++) {
            for (int k = j + 1; k < num_bodies; k++) {
                double dx = bodies[j].x - bodies[k].x;
                double dy = bodies[j].y - bodies[k].y;
                double dist = sqrt(dx * dx + dy * dy);
                double force = G * bodies[j].mass * bodies[k].mass / dist;
                double fx = force * dx / dist;
                double fy = force * dy / dist;
                bodies[j].vx += fx * DT / bodies[j].mass;
                bodies[j].vy += fy * DT / bodies[j].mass;
                bodies[k].vx -= fx * DT / bodies[k].mass;
                bodies[k].vy -= fy * DT / bodies[k].mass;
            }
        }

        // Update the position of each body
        for (int j = 0; j < num_bodies; j++) {
            bodies[j].x += bodies[j].vx * DT;
            bodies[j].y += bodies[j].vy * DT;
        }
    }

    // Print the final positions of the bodies
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d: (%f, %f)\n", i + 1, bodies[i].x, bodies[i].y);
    }

    return 0;
}