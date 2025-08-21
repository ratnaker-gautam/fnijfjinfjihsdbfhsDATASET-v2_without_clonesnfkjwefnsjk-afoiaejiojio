//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Sun and the Earth in kilograms
#define SUN_MASS 1.989e30
#define EARTH_MASS 5.972e24

// Define the gravitational constant in meters cubed per kilogram per second squared
#define G 6.674e-11

// Define the time step in seconds
#define DT 1000

// Define the number of time steps to simulate
#define NUM_STEPS 100000

// Define the initial positions and velocities of the Sun and the Earth in meters and meters per second
double sun_x = 0.0;
double sun_y = 0.0;
double sun_vx = 0.0;
double sun_vy = 0.0;

double earth_x = 1.5e11;
double earth_y = 0.0;
double earth_vx = 3e4;
double earth_vy = 0.0;

// Main function
int main() {
    // Open a file to write the data to
    FILE *fp = fopen("solar_system.txt", "w");

    // Write the initial positions and velocities to the file
    fprintf(fp, "%.15e %.15e %.15e %.15e\n", sun_x, sun_y, sun_vx, sun_vy);
    fprintf(fp, "%.15e %.15e %.15e %.15e\n", earth_x, earth_y, earth_vx, earth_vy);

    // Loop over the time steps
    for (int i = 0; i < NUM_STEPS; i++) {
        // Calculate the force on the Earth from the Sun
        double dx = earth_x - sun_x;
        double dy = earth_y - sun_y;
        double r = sqrt(dx * dx + dy * dy);
        double force = G * SUN_MASS * EARTH_MASS / (r * r);

        // Calculate the acceleration of the Earth
        double ax = force * dx / r;
        double ay = force * dy / r;

        // Update the velocity of the Earth
        earth_vx += ax * DT;
        earth_vy += ay * DT;

        // Update the position of the Earth
        earth_x += earth_vx * DT;
        earth_y += earth_vy * DT;

        // Write the new positions and velocities to the file
        fprintf(fp, "%.15e %.15e %.15e %.15e\n", sun_x, sun_y, sun_vx, sun_vy);
        fprintf(fp, "%.15e %.15e %.15e %.15e\n", earth_x, earth_y, earth_vx, earth_vy);
    }

    // Close the file
    fclose(fp);

    return 0;
}