//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Planet Gravity Simulation
//
// Simulates the gravitational interaction between two planets.

int main(int argc, char *argv[]) {
    // Input validation
    if (argc!= 4) {
        fprintf(stderr, "Usage: planetgravity mass1 mass2 separation\n");
        return 1;
    }

    double mass1 = atof(argv[1]);
    double mass2 = atof(argv[2]);
    double separation = atof(argv[3]);

    // Calculate gravitational constant
    double G = 6.674e-11;

    // Calculate time step
    double dt = 0.01;

    // Calculate initial velocities
    double v1x = 0.0;
    double v1y = 0.0;
    double v2x = 0.0;
    double v2y = 0.0;

    // Simulate the interaction
    for (int i = 0; i < 1000; i++) {
        // Update velocities
        v1x += dt * (G * mass2 / pow(separation, 2.0)) * (v2x - v1x);
        v1y += dt * (G * mass2 / pow(separation, 2.0)) * (v2y - v1y);
        v2x += dt * (G * mass1 / pow(separation, 2.0)) * (v1x - v2x);
        v2y += dt * (G * mass1 / pow(separation, 2.0)) * (v1y - v2y);

        // Update positions
        separation -= (v1x * dt) / 2.0;
        separation -= (v1y * dt) / 2.0;
        separation -= (v2x * dt) / 2.0;
        separation -= (v2y * dt) / 2.0;

        // Update timestep
        dt *= 0.99;
    }

    // Print results
    printf("Planet 1: (%f, %f)\n", v1x, v1y);
    printf("Planet 2: (%f, %f)\n", v2x, v2y);
    printf("Separation: %f\n", separation);

    return 0;
}