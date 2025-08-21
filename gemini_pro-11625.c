//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define DT 0.01 // Time step

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Body;

int main() {
    // Initialize bodies
    Body bodies[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0},
        {1.0, 1.0, 0.0, 0.0, 0.0},
        {1.0, 0.0, 1.0, 0.0, 0.0},
    };
    const int num_bodies = sizeof(bodies) / sizeof(Body);

    // Simulation loop
    for (int i = 0; i < 10000; i++) {
        // Calculate forces
        for (int j = 0; j < num_bodies; j++) {
            for (int k = j + 1; k < num_bodies; k++) {
                double dx = bodies[j].x - bodies[k].x;
                double dy = bodies[j].y - bodies[k].y;
                double r = sqrt(dx * dx + dy * dy);
                double force = G * bodies[j].mass * bodies[k].mass / (r * r);
                double theta = atan2(dy, dx);
                bodies[j].vx += force * cos(theta) / bodies[j].mass * DT;
                bodies[j].vy += force * sin(theta) / bodies[j].mass * DT;
                bodies[k].vx -= force * cos(theta) / bodies[k].mass * DT;
                bodies[k].vy -= force * sin(theta) / bodies[k].mass * DT;
            }
        }

        // Update positions
        for (int j = 0; j < num_bodies; j++) {
            bodies[j].x += bodies[j].vx * DT;
            bodies[j].y += bodies[j].vy * DT;
        }

        // Print positions
        printf("%f %f\n", bodies[0].x, bodies[0].y);
        printf("%f %f\n", bodies[1].x, bodies[1].y);
        printf("%f %f\n", bodies[2].x, bodies[2].y);
        printf("\n");
    }

    return 0;
}