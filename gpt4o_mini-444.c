//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define SCALE 100000000.0  // Scale to make the distances manageable

typedef struct {
    char name[20];
    double distance;         // Distance from the sun in kilometers
    double size;            // Size in kilometers
    double orbitalPeriod;   // Time taken to orbit the sun in Earth days
    double angle;           // Current angle in orbit (in degrees)
} Planet;

void initializePlanets(Planet planets[]) {
    // Define planets: Name, Distance from Sun (km), Size (km), Orbital period (days)
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 57909176;  // Distance from Sun
    planets[0].size = 4879;           // Size
    planets[0].orbitalPeriod = 88;    // Orbital period

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 108208000;  // Distance from Sun
    planets[1].size = 12104;           // Size
    planets[1].orbitalPeriod = 225;    // Orbital period

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 149598262;  // Distance from Sun
    planets[2].size = 12756;           // Size
    planets[2].orbitalPeriod = 365;     // Orbital period

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 227943824;  // Distance from Sun
    planets[3].size = 6792;            // Size
    planets[3].orbitalPeriod = 687;     // Orbital period

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 778340821;   // Distance from Sun
    planets[4].size = 142984;           // Size
    planets[4].orbitalPeriod = 4332;    // Orbital period

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 1426666422;  // Distance from Sun
    planets[5].size = 120536;           // Size
    planets[5].orbitalPeriod = 10759;   // Orbital period

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 2870658186;  // Distance from Sun
    planets[6].size = 50724;            // Size
    planets[6].orbitalPeriod = 30687;   // Orbital period

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 4498396441;  // Distance from Sun
    planets[7].size = 49244;            // Size
    planets[7].orbitalPeriod = 60200;   // Orbital period
}

void updateOrbits(Planet planets[], double timeStep) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (360.0 / planets[i].orbitalPeriod) * timeStep; // Update angle
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;  // Keep the angle within 0 to 360 degrees
        }
    }
}

void displaySolarSystem(Planet planets[], double timeElapsed) {
    printf("\nTime Elapsed: %.0f days\n", timeElapsed);
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle * M_PI / 180.0) / SCALE;
        double y = planets[i].distance * sin(planets[i].angle * M_PI / 180.0) / SCALE;
        printf("Planet: %-10s | Distance from Sun: {:.0f} km | Position: (%.2f, %.2f)\n",
                planets[i].name, planets[i].distance, x, y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    double timeElapsed = 0.0; // Elapsed time in days
    double timeStep = 1.0; // Simulate one day at a time

    for (int year = 0; year < 1; year++) { // Simulate for 1 year
        for (int day = 0; day < 365; day++) {
            updateOrbits(planets, timeStep);
            if (day % 30 == 0) { // Display status every 30 days
                displaySolarSystem(planets, timeElapsed);
            }
            timeElapsed += timeStep;
        }
    }

    return 0;
}