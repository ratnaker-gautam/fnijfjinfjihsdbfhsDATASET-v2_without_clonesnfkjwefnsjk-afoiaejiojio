//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

struct Planet {
    const char *name;
    double distance; // distance from the sun in million km
    double size;     // diameter in km
    double orbitSpeed; // orbital speed in km/s
    double angle;     // current angle in orbit in radians
};

void initializePlanets(struct Planet planets[]) {
    planets[0] = (struct Planet){"Mercury", 57.91, 4879, 47.87, 0.0}; // Mercury
    planets[1] = (struct Planet){"Venus", 108.21, 12104, 35.02, 0.0}; // Venus
    planets[2] = (struct Planet){"Earth", 149.60, 12742, 29.78, 0.0}; // Earth
    planets[3] = (struct Planet){"Mars", 227.92, 6779, 24.07, 0.0}; // Mars
    planets[4] = (struct Planet){"Jupiter", 778.57, 139822, 13.07, 0.0}; // Jupiter
    planets[5] = (struct Planet){"Saturn", 1433.53, 116464, 9.69, 0.0}; // Saturn
    planets[6] = (struct Planet){"Uranus", 2872.46, 50724, 6.81, 0.0}; // Uranus
    planets[7] = (struct Planet){"Neptune", 4495.06, 49244, 5.43, 0.0}; // Neptune
}

void updateOrbits(struct Planet *planet, double timeStep) {
    // Update the angle based on the orbit speed and time step
    planet->angle += (planet->orbitSpeed / planet->distance) * timeStep;
    if (planet->angle >= 2 * PI) {
        planet->angle -= 2 * PI;
    }
}

void displaySolarSystem(struct Planet planets[]) {
    printf("\n----- Solar System Simulation -----\n\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s:\n", planets[i].name);
        printf("  Distance from Sun: %.2f million km\n", planets[i].distance);
        printf("  Size: %.0f km\n", planets[i].size);
        printf("  Current Position: (%.2f million km, %.2f million km)\n\n", x, y);
    }
}

int main() {
    struct Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    double timeStep = 0.1; // Simulating time steps in years
    int steps = 100; // Total number of steps to simulate

    for (int i = 0; i < steps; i++) {
        updateOrbits(&planets[i % NUM_PLANETS], timeStep);
        displaySolarSystem(planets);
        usleep(500000); // Sleep for half a second for better readability
    }

    return 0;
}