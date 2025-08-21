//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100

typedef struct {
    char *name;
    double distance; // Distance from sun in arbitrary units
    double angle;    // Current angle in radians
    double speed;    // Orbital speed in radians per step
} Planet;

void initializePlanets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 0.39, 0, 0.24};
    planets[1] = (Planet){"Venus", 0.72, 0, 0.61};
    planets[2] = (Planet){"Earth", 1.0, 0, 0.05};
    planets[3] = (Planet){"Mars", 1.52, 0, 0.03};
    planets[4] = (Planet){"Jupiter", 5.20, 0, 0.008};
    planets[5] = (Planet){"Saturn", 9.58, 0, 0.003};
    planets[6] = (Planet){"Uranus", 19.22, 0, 0.0015};
    planets[7] = (Planet){"Neptune", 30.05, 0, 0.0013};
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Wrap around angle
        }
    }
}

void displaySolarSystem(Planet planets[]) {
    printf("\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s is at (%.2f, %.2f)\n", planets[i].name, x, y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printf("Simulation Step: %d\n", step + 1);
        displaySolarSystem(planets);
        updatePlanetPositions(planets);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}