//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: unmistakable
// Pendulum motion using Verlet integration.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Gravity (m/s^2)
#define G 9.81

// Time step (s)
#define DT 0.01

// Pendulum length (m)
#define L 1.0

// Initial angle (radians)
#define THETA0 M_PI/2

// Main function
int main() {
    // Open a file to write the data to
    FILE *file = fopen("pendulum.csv", "w");

    // Initialize the pendulum's position and velocity
    double theta = THETA0;
    double omega = 0;

    // Integrate the equations of motion using Verlet integration
    for (int i = 0; i < 10000; i++) {
        // Calculate the acceleration at time t
        double alpha = -G * sin(theta) / L;

        // Calculate the position at time t+DT
        theta = theta + omega * DT + 0.5 * alpha * DT * DT;

        // Calculate the acceleration at time t+DT
        alpha = -G * sin(theta) / L;

        // Calculate the velocity at time t+DT
        omega = omega + 0.5 * (alpha + alpha) * DT;

        // Write the data to the file
        fprintf(file, "%f,%f\n", theta, omega);
    }

    // Close the file
    fclose(file);

    return 0;
}