//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define MAX_PLANETS 8
#define SIMULATION_STEPS 100
#define PI 3.141592653589793

typedef struct {
    char name[20];
    double distanceFromSun;  // distance in million kilometers
    double orbitalSpeed;      // speed in km/s
    double angle;             // current angle in radians
} Planet;

void initializePlanets(Planet planets[]);
void updatePlanetPositions(Planet planets[], int step);
void printPlanetPositions(Planet planets[]);

int main() {
    Planet planets[MAX_PLANETS];
    int i, step;

    initializePlanets(planets);

    for (step = 0; step < SIMULATION_STEPS; step++) {
        printf("\nSimulation Step: %3d\n", step + 1);
        updatePlanetPositions(planets, step);
        printPlanetPositions(planets);
        sleep(1);  // Wait for 1 second before the next step
    }

    return 0;
}

void initializePlanets(Planet planets[]) {
    // Initialize the properties of the planets
    strcpy(planets[0].name, "Mercury");
    planets[0].distanceFromSun = 57.91;  // in million km
    planets[0].orbitalSpeed = 47.87;      // in km/s
    planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].distanceFromSun = 108.2;
    planets[1].orbitalSpeed = 35.02;
    planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].distanceFromSun = 149.6;
    planets[2].orbitalSpeed = 29.78;
    planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distanceFromSun = 227.9;
    planets[3].orbitalSpeed = 24.07;
    planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distanceFromSun = 778.5;
    planets[4].orbitalSpeed = 13.07;
    planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distanceFromSun = 1427;
    planets[5].orbitalSpeed = 9.69;
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distanceFromSun = 2871;
    planets[6].orbitalSpeed = 6.81;
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distanceFromSun = 4497.1;
    planets[7].orbitalSpeed = 5.43;
    planets[7].angle = 0.0;
}

void updatePlanetPositions(Planet planets[], int step) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        // Update angle based on the orbital speed
        planets[i].angle += (planets[i].orbitalSpeed / 100000) * (2 * PI);
        if (planets[i].angle > 2 * PI) {
            planets[i].angle -= 2 * PI;
        }
    }
}

void printPlanetPositions(Planet planets[]) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        double x = planets[i].distanceFromSun * cos(planets[i].angle);
        double y = planets[i].distanceFromSun * sin(planets[i].angle);
        printf("Planet: %s, Position: (%.2f, %.2f) million km\n", 
               planets[i].name, x, y);
    }
}