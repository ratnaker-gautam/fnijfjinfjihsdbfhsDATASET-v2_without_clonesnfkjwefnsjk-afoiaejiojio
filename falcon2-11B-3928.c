//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <math.h>

int main() {
    // Constants
    const double mass = 1.0; // Mass of the ball
    const double radius = 0.1; // Radius of the ball
    const double gravity = 9.8; // Acceleration due to gravity
    const double friction = 0.1; // Friction coefficient
    const double dt = 0.001; // Time step for simulation

    // Initialize variables
    double position[2] = {0.0, 0.0}; // x and y coordinates of the ball
    double velocity[2] = {0.0, 0.0}; // x and y components of the velocity
    double acceleration[2] = {0.0, 0.0}; // x and y components of the acceleration

    // Main loop
    while (1) {
        // Update velocity and position
        velocity[0] += acceleration[0] * dt;
        velocity[1] += acceleration[1] * dt;
        position[0] += velocity[0] * dt;
        position[1] += velocity[1] * dt;

        // Update acceleration due to gravity
        acceleration[0] = gravity;
        acceleration[1] = gravity;

        // Apply friction
        acceleration[0] -= friction * velocity[0];
        acceleration[1] -= friction * velocity[1];

        // Bounce off walls
        if (position[1] > radius + 0.01) {
            velocity[1] = -velocity[1];
            acceleration[1] = -acceleration[1];
        }
        if (position[1] < -radius - 0.01) {
            velocity[1] = -velocity[1];
            acceleration[1] = -acceleration[1];
        }
        if (position[0] > radius + 0.01) {
            velocity[0] = -velocity[0];
            acceleration[0] = -acceleration[0];
        }
        if (position[0] < -radius - 0.01) {
            velocity[0] = -velocity[0];
            acceleration[0] = -acceleration[0];
        }

        // Print current position and velocity
        printf("Position: (%f, %f)\n", position[0], position[1]);
        printf("Velocity: (%f, %f)\n", velocity[0], velocity[1]);

        // Delay before next update
        sleep(dt);
    }
    return 0;
}