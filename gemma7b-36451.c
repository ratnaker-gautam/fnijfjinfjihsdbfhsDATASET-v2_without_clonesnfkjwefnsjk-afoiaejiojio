//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: high level of detail
#include <stdio.h>
#include <math.h>

#define PI 3.14159

int main()
{
    // Define variables
    double mass = 10.0;
    double charge = 2.0;
    double velocity = 0.5;
    double acceleration = 0.2;
    double time = 0.0;
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double dx = 0.0;
    double dy = 0.0;
    double dz = 0.0;

    // Initialize the simulation
    dx = dy = dz = 1.0;
    time = 0.0;

    // Simulate the motion of the particle
    while (time < 10.0)
    {
        // Calculate the acceleration of the particle
        double ax = acceleration;
        double ay = acceleration;
        double az = acceleration;

        // Calculate the change in position of the particle
        dx = velocity * time;
        dy = velocity * time;
        dz = velocity * time;

        // Update the position of the particle
        x += dx;
        y += dy;
        z += dz;

        // Update the time
        time += 0.1;
    }

    // Print the final position of the particle
    printf("The final position of the particle is: (%f, %f, %f)\n", x, y, z);

    return 0;
}