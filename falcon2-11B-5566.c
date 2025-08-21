//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.81 // m/s^2

int main()
{
    // Initialize variables
    float x, y, vx, vy;
    float x_prev, y_prev;
    float dx, dy;
    float time;
    float dist;

    // Set initial conditions
    x = 0;
    y = 1;
    vx = 0;
    vy = -9.81;
    x_prev = 0;
    y_prev = 1;
    dx = 0;
    dy = 0;
    time = 0;
    dist = 0;

    // Main loop
    while (1)
    {
        // Update variables
        x_prev = x;
        y_prev = y;
        x += vx * time;
        y += vy * time;
        dx = x - x_prev;
        dy = y - y_prev;
        time += 0.01;
        dist += sqrt(dx * dx + dy * dy);

        // Bounce off surface
        if (y < 0)
        {
            vy = -vy;
        }
        if (y > 1)
        {
            vy = -vy;
        }

        // Output results
        printf("x: %f, y: %f, vx: %f, vy: %f, dist: %f\n", x, y, vx, vy, dist);
    }

    return 0;
}