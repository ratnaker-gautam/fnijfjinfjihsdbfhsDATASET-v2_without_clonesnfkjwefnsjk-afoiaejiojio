//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_CELestial_BODIES 9
#define PI 3.14159

typedef struct {
    char name[20];
    double distanceFromSun;  // in million km
    double orbitalRadius;     // in million km
    double orbitalPeriod;     // in Earth days
    double angle;             // current angle in radians
} CelestialBody;

void initializeSolarSystem(CelestialBody solarSystem[]) {
    // Sun
    snprintf(solarSystem[0].name, sizeof(solarSystem[0].name), "Sun");
    solarSystem[0].distanceFromSun = 0.0;
    solarSystem[0].orbitalRadius = 0.0;
    solarSystem[0].orbitalPeriod = 0.0;
    solarSystem[0].angle = 0.0;

    // Planets
    const char *planetNames[] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
    double distances[] = {57.91, 108.2, 149.6, 227.9, 778.6, 1433.5, 2872.5, 4495.1}; // in million km
    double periods[] = {88, 225, 365, 687, 4333, 10759, 30687, 60190}; // in Earth days

    for (int i = 1; i < NUM_CELestial_BODIES; i++) {
        snprintf(solarSystem[i].name, sizeof(solarSystem[i].name), "%s", planetNames[i - 1]);
        solarSystem[i].distanceFromSun = distances[i - 1];
        solarSystem[i].orbitalRadius = distances[i - 1];
        solarSystem[i].orbitalPeriod = periods[i - 1];
        solarSystem[i].angle = 0.0;
    }
}

void updatePositions(CelestialBody solarSystem[], int numBodies) {
    for (int i = 1; i < numBodies; i++) {
        solarSystem[i].angle += (2 * PI / solarSystem[i].orbitalPeriod); // Update angle based on orbital period
        if (solarSystem[i].angle >= 2 * PI) {
            solarSystem[i].angle -= 2 * PI; // Keep angle within the range [0, 2*PI]
        }
    }
}

void displayPositions(const CelestialBody solarSystem[], int numBodies) {
    printf("\nPositions of celestial bodies:\n");
    printf("----------------------------------\n");
    printf("Body\tDistance from Sun (Mm)\tAngle (degrees)\n");
    for (int i = 0; i < numBodies; i++) {
        double angleInDegrees = solarSystem[i].angle * (180.0 / PI);
        printf("%s\t%.2f\t\t\t%.2f\n", solarSystem[i].name, solarSystem[i].distanceFromSun, angleInDegrees);
    }
}

int main() {
    CelestialBody solarSystem[NUM_CELestial_BODIES];
    initializeSolarSystem(solarSystem);

    while (1) {
        updatePositions(solarSystem, NUM_CELestial_BODIES);
        displayPositions(solarSystem, NUM_CELestial_BODIES);
        sleep(1); // Simulate time passing (1 second per update)
    }

    return 0;
}