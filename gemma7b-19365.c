//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

int main()
{
    double mass1 = 1000, mass2 = 2000;
    double x1 = 0, y1 = 0, z1 = 0;
    double x2 = 1, y2 = 1, z2 = 0;
    double v1x = 0, v1y = 0, v1z = 0;
    double v2x = 0, v2y = 0, v2z = 0;

    double t = 0, dt = 0.01;

    // Simulation loop
    while (t < 10)
    {
        // Calculate acceleration of masses
        double ax1 = (G * mass2 * (x2 - x1) / mass1) / mass1;
        double ay1 = (G * mass2 * (y2 - y1) / mass1) / mass1;
        double az1 = (G * mass2 * (z2 - z1) / mass1) / mass1;

        double ax2 = (G * mass1 * (x1 - x2) / mass2) / mass2;
        double ay2 = (G * mass1 * (y1 - y2) / mass2) / mass2;
        double az2 = (G * mass1 * (z1 - z2) / mass2) / mass2;

        // Update positions and velocities
        x1 += v1x * dt;
        y1 += v1y * dt;
        z1 += v1z * dt;

        x2 += v2x * dt;
        y2 += v2y * dt;
        z2 += v2z * dt;

        // Calculate forces acting on masses
        double f1x = ax1 * mass1;
        double f1y = ay1 * mass1;
        double f1z = az1 * mass1;

        double f2x = ax2 * mass2;
        double f2y = ay2 * mass2;
        double f2z = az2 * mass2;

        // Print forces and positions
        printf("Time: %.2lf\n", t);
        printf("Mass 1 position: (%f, %f, %f)\n", x1, y1, z1);
        printf("Mass 1 force: (%f, %f, %f)\n", f1x, f1y, f1z);
        printf("Mass 2 position: (%f, %f, %f)\n", x2, y2, z2);
        printf("Mass 2 force: (%f, %f, %f)\n", f2x, f2y, f2z);

        t += dt;
    }

    return 0;
}