//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <string.h>

#define NUM_PLANETS 8

typedef struct {
    char name[20];
    double distance; // in million km from sun
    double size; // in km
    double orbitSpeed; // in km/s
    double angle; // current angle in orbit
} Planet;

void initializePlanets(Planet planets[]) {
    // Setting planet properties
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 57.91;
    planets[0].size = 2439.7;
    planets[0].orbitSpeed = 47.87;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 108.2;
    planets[1].size = 6051.8;
    planets[1].orbitSpeed = 35.02;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 149.6;
    planets[2].size = 6371;
    planets[2].orbitSpeed = 29.78;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 227.9;
    planets[3].size = 3389.5;
    planets[3].orbitSpeed = 24.077;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 778.5;
    planets[4].size = 69911;
    planets[4].orbitSpeed = 13.07;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 1427;
    planets[5].size = 58232;
    planets[5].orbitSpeed = 9.69;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 2871;
    planets[6].size = 25362;
    planets[6].orbitSpeed = 6.81;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 4497.1;
    planets[7].size = 24622;
    planets[7].orbitSpeed = 5.43;
}

void updatePlanetPosition(Planet *planet, double time) {
    planet->angle += (planet->orbitSpeed * time / planet->distance) * 3600; // angle in degrees
    if (planet->angle >= 360.0) 
        planet->angle -= 360.0; // Keep angle within 0-360 degrees
}

void printPlanetStatus(Planet planets[]) {
    printf("Current status of the Solar System:\n");
    printf("--------------------------------------------------\n");
    printf("Name         Distance (M km)     Size (km)    Orbit Angle (degrees)\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%-12s %-20.2f %-10.2f %-20.2f\n", 
               planets[i].name, planets[i].distance, planets[i].size, planets[i].angle);
    }
    printf("--------------------------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    double simulationTime = 0.0;
    double timeIncrement = 0.1; // in seconds

    while (1) {
        printPlanetStatus(planets);

        // Update each planet's position based on the time increment
        for (int i = 0; i < NUM_PLANETS; i++) {
            updatePlanetPosition(&planets[i], timeIncrement);
        }

        // Sleep for visualization (to simulate the passing time)
        usleep(500000); // 0.5 second
        simulationTime += timeIncrement;
    }

    return 0;
}