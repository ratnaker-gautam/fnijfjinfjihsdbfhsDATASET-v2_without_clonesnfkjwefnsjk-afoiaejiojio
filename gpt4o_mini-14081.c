//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define NUM_PLANETS 8
#define TIME_STEP 0.1
#define ORBITAL_RADIUS_SCALE 100.0

typedef struct {
    char name[20];
    double distanceFromSun; // in million kilometers
    double orbitalSpeed;    // in km/s
    double angle;           // in radians
} Planet;

void initializePlanets(Planet planets[]) {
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
    planets[5].distanceFromSun = 1433.5;
    planets[5].orbitalSpeed = 9.69;
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distanceFromSun = 2872.5;
    planets[6].orbitalSpeed = 6.81;
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distanceFromSun = 4495.1;
    planets[7].orbitalSpeed = 5.43;
    planets[7].angle = 0.0;
}

void updatePlanetPositions(Planet planets[], double timeElapsed) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].orbitalSpeed / ORBITAL_RADIUS_SCALE) * timeElapsed;
        // Ensure angle wraps around
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI;
        }
    }
}

void printSimulationState(Planet planets[], int step) {
    printf("\nSimulation step: %d\n", step);
    printf("---------------------------------------------------------\n");
    printf("%-10s | %-12s | %-12s | %-12s\n", "Planet", "Distance (M km)", "Speed (km/s)", "Angle (rad)");
    printf("---------------------------------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%-10s | %-12.2f | %-12.2f | %-12.2f\n", planets[i].name, planets[i].distanceFromSun, planets[i].orbitalSpeed, planets[i].angle);
    }
    printf("---------------------------------------------------------\n");
}

void paranoidCheck(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        if (planets[i].distanceFromSun < 0) {
            fprintf(stderr, "Alert! %s is too close to the Sun! Distance: %f\n", planets[i].name, planets[i].distanceFromSun);
            exit(EXIT_FAILURE);
        }
        if (planets[i].angle < 0 || planets[i].angle > 2 * M_PI) {
            fprintf(stderr, "Warning! %s has an abnormal angle: %f\n", planets[i].name, planets[i].angle);
        }
    }
}

int main() {
    srand(time(NULL));
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    const int simulationSteps = 100;
    for (int step = 0; step < simulationSteps; step++) {
        if (step % 10 == 0) {
            paranoidCheck(planets);
        }
        updatePlanetPositions(planets, TIME_STEP);
        printSimulationState(planets, step);
        // Simulating paranoia with random checks
        if (rand() % 15 == 0) {
            printf("The universe might be at risk! Proceed with caution...\n");
        }
    }

    return 0;
}