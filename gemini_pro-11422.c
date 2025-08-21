//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass;
    double x, y;
    double vx, vy;
} Body;

int main() {
    // Initialize bodies
    Body bodies[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0}, // Sun
        {0.000003, 0.0, 1.0, 0.0, 2.0} // Earth
    };

    const int nbodies = sizeof(bodies) / sizeof(Body);

    // Time step
    const double dt = 0.001;

    // Simulation loop
    for (int t = 0; t < 100000; t++) {
        // Calculate forces
        for (int i = 0; i < nbodies; i++) {
            bodies[i].vx = 0.0;
            bodies[i].vy = 0.0;
            for (int j = 0; j < nbodies; j++) {
                if (i == j) continue;

                // Calculate distance between bodies
                double dx = bodies[i].x - bodies[j].x;
                double dy = bodies[i].y - bodies[j].y;
                double r = sqrt(dx * dx + dy * dy);

                // Calculate force
                double f = G * bodies[i].mass * bodies[j].mass / (r * r * r);

                // Calculate acceleration
                double ax = f * dx / r;
                double ay = f * dy / r;

                // Update velocities
                bodies[i].vx += ax * dt;
                bodies[i].vy += ay * dt;
            }
        }

        // Update positions
        for (int i = 0; i < nbodies; i++) {
            bodies[i].x += bodies[i].vx * dt;
            bodies[i].y += bodies[i].vy * dt;
        }

        // Print positions
        for (int i = 0; i < nbodies; i++) {
            printf("%f %f\n", bodies[i].x, bodies[i].y);
        }
        printf("\n");
    }

    return 0;
}