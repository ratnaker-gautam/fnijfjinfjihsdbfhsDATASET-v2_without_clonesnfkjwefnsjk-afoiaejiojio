//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: all-encompassing
#include <stdio.h>
#include <math.h>

#define NUM_PLANETS 8

// Define the masses of the planets
double masses[] = {
    3.58e24,
    5.97e24,
    1.0e25,
    1.89e25,
    5.03e24,
    1.0e26,
    8.98e24,
    1.9e25
};

// Define the orbital radii of the planets
double radii[] = {
    1.52e11,
    2.28e11,
    3.84e11,
    5.20e11,
    9.24e11,
    1.52e12,
    2.28e12,
    3.84e12
};

// Define the orbital speeds of the planets
double speeds[] = {
    29.78e3,
    24.52e3,
    16.61e3,
    12.14e3,
    8.61e3,
    4.80e3,
    3.22e3,
    2.21e3
};

// Define the colors of the planets
char colors[] = {
    'R',
    'G',
    'B',
    'Y',
    'O',
    'P',
    'C',
    'M'
};

int main() {
    // Initialize the simulation
    int i;
    for (i = 0; i < NUM_PLANETS; i++) {
        // Calculate the orbital acceleration of each planet
        double acceleration = masses[i] / radii[i] * speeds[i] * speeds[i];

        // Print the planet's name, mass, radius, speed, and acceleration
        printf("Planet %c:\n", colors[i]);
        printf("Mass: %.2e kg\n", masses[i]);
        printf("Radius: %.2e km\n", radii[i]);
        printf("Speed: %.2e km/s\n", speeds[i]);
        printf("Acceleration: %.2e m/s^2\n", acceleration);
        printf("\n");
    }

    return 0;
}