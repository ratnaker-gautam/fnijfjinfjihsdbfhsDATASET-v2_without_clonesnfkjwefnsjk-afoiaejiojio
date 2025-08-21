//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: lively
#include <stdio.h>
#include <math.h>
#include <unistd.h>

// Constants
#define SUN_RADIUS 3
#define PLANET_RADIUS 1
#define NUM_PLANETS 8
#define SIMULATION_STEPS 360

typedef struct {
    const char* name;
    double distance; // in arbitrary units
    double orbitalPeriod; // in seconds
    double angle; // current angle in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 4.88, 0.2408467 * 365 * 24 * 60 * 60, 0.0};
    planets[1] = (Planet){"Venus", 12.14, 0.61519726 * 365 * 24 * 60 * 60, 0.0};
    planets[2] = (Planet){"Earth", 15.0, 1.0 * 365 * 24 * 60 * 60, 0.0};
    planets[3] = (Planet){"Mars", 22.79, 1.8808158 * 365 * 24 * 60 * 60, 0.0};
    planets[4] = (Planet){"Jupiter", 77.84, 11.862 * 365 * 24 * 60 * 60, 0.0};
    planets[5] = (Planet){"Saturn", 142.67, 29.4571 * 365 * 24 * 60 * 60, 0.0};
    planets[6] = (Planet){"Uranus", 287.1, 84.0205 * 365 * 24 * 60 * 60, 0.0};
    planets[7] = (Planet){"Neptune", 449.5, 164.8 * 365 * 24 * 60 * 60, 0.0};
}

void updatePlanetPositions(Planet planets[], double timeElapsed) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (360.0 / planets[i].orbitalPeriod) * timeElapsed;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;
        }
    }
}

void printSolarSystem(Planet planets[]) {
    printf("\nCurrent positions of the Solar System:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle * M_PI / 180);
        double y = planets[i].distance * sin(planets[i].angle * M_PI / 180);
        printf("%s is at (%.2f, %.2f)\n", planets[i].name, x, y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    double timeElapsed = 1.0; // each step simulates 1 second of orbital time

    while (1) {
        printSolarSystem(planets);
        updatePlanetPositions(planets, timeElapsed);
        sleep(1); // wait for 1 second
    }

    return 0;
}