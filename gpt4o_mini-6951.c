//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define G 6.67430e-11 // Gravitational constant

typedef struct {
    char name[20];
    double mass; // in kg
    double distance; // from the sun in meters
    double velocity; // in meters per second
    double angle; // in radians
} Planet;

void initializePlanets(Planet planets[]) {
    sprintf(planets[0].name, "Mercury");
    planets[0].mass = 3.285e23;
    planets[0].distance = 5.791e10;
    planets[0].velocity = 47.87e3;
    planets[0].angle = 0.0;

    sprintf(planets[1].name, "Venus");
    planets[1].mass = 4.867e24;
    planets[1].distance = 1.082e11;
    planets[1].velocity = 35.02e3;
    planets[1].angle = 0.0;

    sprintf(planets[2].name, "Earth");
    planets[2].mass = 5.972e24;
    planets[2].distance = 1.496e11;
    planets[2].velocity = 29.78e3;
    planets[2].angle = 0.0;

    sprintf(planets[3].name, "Mars");
    planets[3].mass = 6.417e23;
    planets[3].distance = 2.279e11;
    planets[3].velocity = 24.07e3;
    planets[3].angle = 0.0;

    sprintf(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].distance = 7.785e11;
    planets[4].velocity = 13.07e3;
    planets[4].angle = 0.0;

    sprintf(planets[5].name, "Saturn");
    planets[5].mass = 5.683e26;
    planets[5].distance = 1.434e12;
    planets[5].velocity = 9.69e3;
    planets[5].angle = 0.0;

    sprintf(planets[6].name, "Uranus");
    planets[6].mass = 8.681e25;
    planets[6].distance = 2.871e12;
    planets[6].velocity = 6.81e3;
    planets[6].angle = 0.0;

    sprintf(planets[7].name, "Neptune");
    planets[7].mass = 1.024e26;
    planets[7].distance = 4.495e12;
    planets[7].velocity = 5.43e3;
    planets[7].angle = 0.0;
}

void simulateOrbit(Planet *planet, double timeStep) {
    // Update angle based on velocity
    planet->angle += (planet->velocity / planet->distance) * timeStep;
}

void print_positions(Planet planets[]) {
    printf("\nPositions of the planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s: (%.2e, %.2e)\n", planets[i].name, x, y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    double simulationTime = 365.25 * 24 * 3600; // one year in seconds
    double timeStep = 60 * 60 * 24; // one day in seconds

    for (double t = 0; t < simulationTime; t += timeStep) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            simulateOrbit(&planets[i], timeStep);
        }
        print_positions(planets);
        usleep(100000); // Sleep for 0.1 seconds to visualize the orbit
    }

    return 0;
}