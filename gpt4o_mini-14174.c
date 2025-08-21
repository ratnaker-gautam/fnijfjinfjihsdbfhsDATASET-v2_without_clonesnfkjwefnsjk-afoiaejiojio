//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define PI 3.14159265359

// Planet structure
typedef struct {
    char name[20];
    double distanceFromSun; // in million km
    double orbitalPeriod; // in Earth days
    double angle; // current angle in degrees
} Planet;

// Function to update the position of each planet
void updatePlanetPosition(Planet* planet) {
    planet->angle += (360.0 / planet->orbitalPeriod);
    if (planet->angle >= 360.0) {
        planet->angle -= 360.0;
    }
}

// Function to print the position of each planet
void printSolarSystem(Planet* planets) {
    system("clear"); // Clear the console for better visualization
    printf("Solar System Simulation:\n\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distanceFromSun * cos(planets[i].angle * PI / 180.0);
        double y = planets[i].distanceFromSun * sin(planets[i].angle * PI / 180.0);
        printf("%s: Position (%0.2f, %0.2f) million km\n", planets[i].name, x, y);
    }
    printf("\n");
}

// Function to initialize planets
void initializePlanets(Planet* planets) {
    strcpy(planets[0].name, "Mercury");
    planets[0].distanceFromSun = 57.91;
    planets[0].orbitalPeriod = 88;

    strcpy(planets[1].name, "Venus");
    planets[1].distanceFromSun = 108.21;
    planets[1].orbitalPeriod = 225;

    strcpy(planets[2].name, "Earth");
    planets[2].distanceFromSun = 149.60;
    planets[2].orbitalPeriod = 365;

    strcpy(planets[3].name, "Mars");
    planets[3].distanceFromSun = 227.92;
    planets[3].orbitalPeriod = 687;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distanceFromSun = 778.57;
    planets[4].orbitalPeriod = 4333;

    strcpy(planets[5].name, "Saturn");
    planets[5].distanceFromSun = 1433.5;
    planets[5].orbitalPeriod = 10759;

    strcpy(planets[6].name, "Uranus");
    planets[6].distanceFromSun = 2872.5;
    planets[6].orbitalPeriod = 30687;

    strcpy(planets[7].name, "Neptune");
    planets[7].distanceFromSun = 4495.1;
    planets[7].orbitalPeriod = 60200;

    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle = 0;
    }
}

int main() {
    Planet* planets = malloc(NUM_PLANETS * sizeof(Planet));
    if (planets == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    initializePlanets(planets);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printSolarSystem(planets);
        for (int i = 0; i < NUM_PLANETS; i++) {
            updatePlanetPosition(&planets[i]);
        }
        usleep(500000); // Sleep for 0.5 seconds
    }

    free(planets);
    return 0;
}