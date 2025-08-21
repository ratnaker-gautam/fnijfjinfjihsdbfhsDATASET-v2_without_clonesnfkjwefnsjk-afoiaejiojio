//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the object
#define MASS 1.0

// Define the gravitational constant
#define G 9.81

// Define the time step
#define DT 0.01

// Define the number of time steps
#define NUM_STEPS 1000

// Define the position of the object
double x = 0.0;
double y = 0.0;

// Define the velocity of the object
double vx = 0.0;
double vy = 0.0;

// Define the acceleration of the object
double ax = 0.0;
double ay = 0.0;

// Main function
int main() {
    // Open a file to store the data
    FILE *fp = fopen("data.txt", "w");

    // Loop over the time steps
    for (int i = 0; i < NUM_STEPS; i++) {
        // Calculate the acceleration of the object
        ax = -G * MASS * x / pow(x * x + y * y, 1.5);
        ay = -G * MASS * y / pow(x * x + y * y, 1.5);

        // Calculate the velocity of the object
        vx += ax * DT;
        vy += ay * DT;

        // Calculate the position of the object
        x += vx * DT;
        y += vy * DT;

        // Write the data to the file
        fprintf(fp, "%f,%f,%f\n", x, y, sqrt(vx*vx+vy*vy));
    }

    // Close the file
    fclose(fp);

    return 0;
}