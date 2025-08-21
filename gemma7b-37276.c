//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: grateful
#include <stdio.h>
#include <math.h>

#define PI 3.14159

// Define the masses of the planets
double mass[] = {
    1.0e30,
    5.9e24,
    3.3e24,
    8.9e24,
    1.9e24,
    5.0e24,
    9.5e24,
    1.0e25
};

// Define the orbital radii of the planets
double radius[] = {
    1.51e11,
    2.28e11,
    3.80e11,
    5.20e11,
    9.24e11,
    1.52e12,
    2.20e12,
    3.40e12
};

// Define the orbital velocities of the planets
double velocity[] = {
    0.0167,
    0.0142,
    0.0134,
    0.0124,
    0.0108,
    0.0088,
    0.0062,
    0.0044
};

// Simulate the Solar System
int main() {
    int i;

    // Print the planets
    for (i = 0; i < 8; i++) {
        printf("Planet %d: mass = %.2e, radius = %.2e, velocity = %.2e\n", i + 1, mass[i], radius[i], velocity[i]);
    }

    return 0;
}