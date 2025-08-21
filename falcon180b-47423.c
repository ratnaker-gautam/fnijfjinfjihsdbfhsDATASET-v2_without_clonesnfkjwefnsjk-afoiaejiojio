//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the maximum speed and acceleration of the vehicle
#define MAX_SPEED 10.0
#define ACCELERATION 1.0

// Define the initial position and velocity of the vehicle
double x = 0.0;
double y = 0.0;
double vx = 0.0;
double vy = 0.0;

// Define the functions for updating the position and velocity of the vehicle
void updatePosition(double dt) {
    x += vx * dt;
    y += vy * dt;
}

void updateVelocity(double acc, double dt) {
    vx += acc * cos(vx);
    vy += acc * sin(vx);
}

// Define the main function for simulating the vehicle
int main() {
    // Initialize the random seed for generating the initial velocity
    srand(time(NULL));

    // Generate the initial velocity of the vehicle
    double angle = rand() % 360;
    vx = cos(angle) * MAX_SPEED;
    vy = sin(angle) * MAX_SPEED;

    // Simulate the vehicle for 10 seconds
    double dt = 0.1;
    for (int i = 0; i < 100; i++) {
        // Update the position and velocity of the vehicle
        updatePosition(dt);
        updateVelocity(ACCELERATION, dt);

        // Limit the speed of the vehicle
        if (sqrt(vx*vx + vy*vy) > MAX_SPEED) {
            vx = vx * MAX_SPEED / sqrt(vx*vx + vy*vy);
            vy = vy * MAX_SPEED / sqrt(vx*vx + vy*vy);
        }

        // Print the current position and velocity of the vehicle
        printf("Position: (%.2f, %.2f)\n", x, y);
        printf("Velocity: (%.2f, %.2f)\n", vx, vy);

        // Wait for 10 milliseconds
        usleep(10000);
    }

    return 0;
}