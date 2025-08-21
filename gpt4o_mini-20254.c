//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: calm
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define MAX_ORBIT_RADIUS 30

typedef struct {
    char name[20];
    float distanceFromSun; // in arbitrary units
    float speed;           // in arbitrary units per second
    float angle;           // current angle in orbit
} Planet;

void initializePlanets(Planet planets[]) {
    // Initializing planets with names, distances, and speeds
    strcpy(planets[0].name, "Mercury");
    planets[0].distanceFromSun = 3.2;
    planets[0].speed = 0.02;
    
    strcpy(planets[1].name, "Venus");
    planets[1].distanceFromSun = 5.5;
    planets[1].speed = 0.015;
    
    strcpy(planets[2].name, "Earth");
    planets[2].distanceFromSun = 7.0;
    planets[2].speed = 0.01;

    strcpy(planets[3].name, "Mars");
    planets[3].distanceFromSun = 10.0;
    planets[3].speed = 0.007;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distanceFromSun = 15.0;
    planets[4].speed = 0.005;

    strcpy(planets[5].name, "Saturn");
    planets[5].distanceFromSun = 20.0;
    planets[5].speed = 0.003;

    strcpy(planets[6].name, "Uranus");
    planets[6].distanceFromSun = 25.0;
    planets[6].speed = 0.002;

    strcpy(planets[7].name, "Neptune");
    planets[7].distanceFromSun = 30.0;
    planets[7].speed = 0.001;
}

void displaySolarSystem(Planet planets[]) {
    printf("\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        int orbitSpace = (int)(planets[i].distanceFromSun);
        printf("%s: ", planets[i].name);
        for (int j = 0; j < orbitSpace; j++) {
            printf(" ");
        }
        printf("O\n");
    }
    printf("\n");
}

void simulateOrbit(Planet planets[]) {
    const int simulationTime = 50; // runs for 50 time units
    for (int t = 0; t < simulationTime; t++) {
        printf("Time: %d\n", t);
        displaySolarSystem(planets);

        for (int i = 0; i < NUM_PLANETS; i++) {
            planets[i].angle += planets[i].speed;
            if (planets[i].angle >= 360.0) planets[i].angle -= 360.0;
        }

        usleep(500000); // sleep for half a second
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    simulateOrbit(planets);
    
    printf("Simulation ended. Thank you for observing our solar system.\n");
    return 0;
}