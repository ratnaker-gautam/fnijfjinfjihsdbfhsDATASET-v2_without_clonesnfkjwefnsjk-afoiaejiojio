//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_MASS 1.989e30 // kg

typedef struct {
    double distance; // Distance from the Sun (in kilometers)
    double mass;     // Mass of the planet (in kg)
    double speed;    // Orbital speed (in km/s)
    double angle;    // Current angle in radians
    const char* name; // Name of the planet
} Planet;

// Function to update the position of the planets
void update_planets(Planet* planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].speed / planets[i].distance) * (M_PI / 180.0);
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI;
        }
    }
}

// Function to print the positions of the planets
void print_positions(Planet* planets) {
    printf("\nCurrent Positions of the Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s: (%.2f km, %.2f km)\n", planets[i].name, x, y);
    }
    printf("\n");
}

// Main function
int main() {
    Planet planets[NUM_PLANETS] = {
        { 57.91e6, 3.30e24, 47.87, 0.0, "Mercury" },
        { 108.21e6, 4.87e24, 35.02, 0.0, "Venus" },
        { 149.60e6, 5.97e24, 29.78, 0.0, "Earth" },
        { 227.92e6, 0.642e24, 24.07, 0.0, "Mars" },
        { 778.57e6, 1898.0e24, 13.07, 0.0, "Jupiter" },
        { 1427.0e6, 568.0e24, 9.69, 0.0, "Saturn" },
        { 2871.0e6, 86.8e24, 6.81, 0.0, "Uranus" },
        { 4497.1e6, 102.0e24, 5.43, 0.0, "Neptune" }
    };

    while (1) {
        update_planets(planets);
        print_positions(planets);
        sleep(1); // Pause for a second before updating again
    }
    return 0;
}