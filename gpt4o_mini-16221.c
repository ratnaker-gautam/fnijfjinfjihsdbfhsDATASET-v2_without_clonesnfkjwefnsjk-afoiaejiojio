//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 360  // Number of steps in the simulation

typedef struct {
    const char *name;
    double distance;  // Distance from the Sun in million km
    double speed;     // Orbital speed in degrees per year
    double position;  // Current position in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 57.9, 47.87, 0.0};
    planets[1] = (Planet){"Venus", 108.2, 35.02, 0.0};
    planets[2] = (Planet){"Earth", 149.6, 29.78, 0.0};
    planets[3] = (Planet){"Mars", 227.9, 24.07, 0.0};
    planets[4] = (Planet){"Jupiter", 778.6, 13.07, 0.0};
    planets[5] = (Planet){"Saturn", 1433.5, 9.69, 0.0};
    planets[6] = (Planet){"Uranus", 2872.5, 6.81, 0.0};
    planets[7] = (Planet){"Neptune", 4495.1, 5.43, 0.0};
}

void updatePlanetPositions(Planet planets[], int step) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].position += (planets[i].speed / 360) * step; // Move forward based on speed
        if (planets[i].position >= 360.0) {
            planets[i].position -= 360.0; // Wrap around
        }
    }
}

void displaySolarSystem(Planet planets[]) {
    printf("\nSolar System Simulation\n");
    printf("-----------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Distance = %.1f million km, Position = %.2f degrees\n",
               planets[i].name, planets[i].distance, planets[i].position);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int step = 1; step <= SIMULATION_STEPS; step++) {
        updatePlanetPositions(planets, step);
        displaySolarSystem(planets);
        usleep(500000); // Sleep for 500ms to slow down the display
    }

    return 0;
}