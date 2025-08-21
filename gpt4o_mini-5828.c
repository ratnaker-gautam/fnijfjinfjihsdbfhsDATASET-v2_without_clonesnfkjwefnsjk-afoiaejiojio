//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define TIMESTEP 0.1
#define ORBITAL_SCALE 200 // For visual display scaling

typedef struct Planet {
    char name[20];
    double distance; // Distance from the sun in arbitrary units
    double orbitSpeed; // Speed of orbit in radians/sec
    double angle; // Current angle in radians
} Planet;

void initializePlanets(Planet *planets) {
    // Initialize planets with distance from sun and speed of orbit
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 0.39;
    planets[0].orbitSpeed = 4.74;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 0.72;
    planets[1].orbitSpeed = 3.50;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 1.00;
    planets[2].orbitSpeed = 2.98;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 1.52;
    planets[3].orbitSpeed = 2.41;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 5.20;
    planets[4].orbitSpeed = 1.31;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 9.58;
    planets[5].orbitSpeed = 0.97;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 19.22;
    planets[6].orbitSpeed = 0.68;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 30.07;
    planets[7].orbitSpeed = 0.54;
}

void updatePlanetPositions(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].orbitSpeed * TIMESTEP;
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI;
        }
    }
}

void displaySolarSystem(Planet *planets) {
    system("clear"); // Clear console

    printf("Solar System Simulation\n");
    printf("========================\n");
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        int pos = (int)(planets[i].distance * ORBITAL_SCALE);
        printf("%s: ", planets[i].name);
        
        for (int j = 0; j < pos; j++) {
            printf(" ");
        }
        printf("o\n");
    }
    
    usleep(200000); // Sleep for 200 milliseconds
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        updatePlanetPositions(planets);
        displaySolarSystem(planets);
    }

    return 0;
}