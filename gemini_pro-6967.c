//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define G 6.67408e-11
#define dt 0.01
#define NUM_BODIES 10
typedef struct {
    double m;
    double x;
    double y;
    double vx;
    double vy;
} Body;
Body bodies[NUM_BODIES];
int main() {
    // Initialize bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].m = 1.0;
        bodies[i].x = i;
        bodies[i].y = i;
        bodies[i].vx = 0.0;
        bodies[i].vy = 0.0;
    }
    // Main simulation loop
    for (int t = 0; t < 1000; t++) {
        // Calculate gravitational forces
        for (int i = 0; i < NUM_BODIES; i++) {
            for (int j = i + 1; j < NUM_BODIES; j++) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double r2 = dx * dx + dy * dy;
                double f = G * bodies[i].m * bodies[j].m / r2;
                bodies[i].vx += dt * f * dx / sqrt(r2);
                bodies[i].vy += dt * f * dy / sqrt(r2);
                bodies[j].vx -= dt * f * dx / sqrt(r2);
                bodies[j].vy -= dt * f * dy / sqrt(r2);
            }
        }
        // Update positions
        for (int i = 0; i < NUM_BODIES; i++) {
            bodies[i].x += dt * bodies[i].vx;
            bodies[i].y += dt * bodies[i].vy;
        }
    }
    // Print results
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n",
               i, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    return 0;
}