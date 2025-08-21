//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define PI 3.14159265

typedef struct {
    char name[20];
    float distanceFromSun; // in millions of km
    float orbitalSpeed;    // in km/s
    float angle;           // current angle
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planets with fictional orbital distances and speeds
    strcpy(planets[0].name, "Mercury");
    planets[0].distanceFromSun = 57.91;
    planets[0].orbitalSpeed = 47.87;
    planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].distanceFromSun = 108.21;
    planets[1].orbitalSpeed = 35.02;
    planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].distanceFromSun = 149.60;
    planets[2].orbitalSpeed = 29.78;
    planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distanceFromSun = 227.92;
    planets[3].orbitalSpeed = 24.07;
    planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distanceFromSun = 778.57;
    planets[4].orbitalSpeed = 13.07;
    planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distanceFromSun = 1426.2;
    planets[5].orbitalSpeed = 9.69;
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distanceFromSun = 2871.0;
    planets[6].orbitalSpeed = 6.81;
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distanceFromSun = 4495.1;
    planets[7].orbitalSpeed = 5.43;
    planets[7].angle = 0.0;
}

void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate new angle by adding the distance traveled in this step
        planets[i].angle += (planets[i].orbitalSpeed / planets[i].distanceFromSun) * 360; // degrees
        if (planets[i].angle >= 360) {
            planets[i].angle -= 360; // keep the angle within 0-360 degrees
        }
    }
}

void printSolarSystem(Planet planets[]) {
    printf("\nCurrent states of the Solar System:\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Distance from Sun: %.2f million km, Angle: %.2f degrees\n",
               planets[i].name, planets[i].distanceFromSun, planets[i].angle);
    }
    printf("--------------------------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printSolarSystem(planets);
        updatePlanets(planets);
        usleep(500000); // Sleep for 0.5 seconds to simulate time
    }

    printf("Simulation completed after %d steps.\n", SIMULATION_STEPS);
    return 0;
}