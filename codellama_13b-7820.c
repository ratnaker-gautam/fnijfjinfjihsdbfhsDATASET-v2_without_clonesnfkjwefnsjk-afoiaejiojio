//Code Llama-13B DATASET v1.0 Category: Simulation of the Solar System ; Style: surprised
/*
 * Unique C Simulation of the Solar System
 * Program in a surprised style
 */

#include <stdio.h>
#include <stdlib.h>

int main() {
    // Define the planets in the solar system
    char planets[8][10] = {
        "Mercury",
        "Venus",
        "Earth",
        "Mars",
        "Jupiter",
        "Saturn",
        "Uranus",
        "Neptune"
    };

    // Define the distances between the planets
    float distances[8] = {
        0.39,
        0.72,
        1.0,
        1.52,
        5.2,
        9.5,
        19.2,
        30.1
    };

    // Define the orbital periods of the planets
    float orbital_periods[8] = {
        0.24,
        0.62,
        1.0,
        1.88,
        11.86,
        29.46,
        84.01,
        164.8
    };

    // Print the planets and their distances
    printf("The planets of the solar system are:\n");
    for (int i = 0; i < 8; i++) {
        printf("%s is %0.2f AU away and takes %0.2f years to complete an orbit\n", planets[i], distances[i], orbital_periods[i]);
    }

    return 0;
}