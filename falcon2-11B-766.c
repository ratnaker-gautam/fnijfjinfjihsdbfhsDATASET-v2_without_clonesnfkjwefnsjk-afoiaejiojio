//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <math.h>

int main() {
    // Initial velocity vector components
    double vx = 50.0;
    double vy = 0.0;

    // Acceleration due to gravity
    double g = 9.8;

    // Initial position
    double x = 0.0;
    double y = 0.0;

    // Time step
    double dt = 0.01;

    // Maximum number of steps
    int num_steps = 1000;

    // Initialize variables
    double dx = 0.0;
    double dy = 0.0;
    double t = 0.0;

    // Simulate projectile motion
    for (int i = 0; i < num_steps; i++) {
        // Calculate acceleration
        double ax = 0.0;
        double ay = 0.0;
        if (vx!= 0.0) {
            ax = g / vx;
        }
        if (vy!= 0.0) {
            ay = g / vy;
        }

        // Calculate velocities
        vx += ax * dt;
        vy += ay * dt;

        // Calculate position
        x += vx * dt;
        y += vy * dt;

        // Update variables
        dx = vx * dt;
        dy = vy * dt;
        t += dt;
    }

    // Print results
    printf("x = %.2f, y = %.2f\n", x, y);
    printf("dx = %.2f, dy = %.2f\n", dx, dy);
    printf("t = %.2f\n", t);

    return 0;
}