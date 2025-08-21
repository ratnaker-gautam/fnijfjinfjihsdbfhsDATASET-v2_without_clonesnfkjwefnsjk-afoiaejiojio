//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: safe
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    double distance; // Distance from the sun in million km
    double orbitSpeed; // Speed of orbit in km/s
    double angle; // Current angle in radians
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planets with some data
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 57.91;
    planets[0].orbitSpeed = 47.87;
    planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 108.21;
    planets[1].orbitSpeed = 35.02;
    planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 149.60;
    planets[2].orbitSpeed = 29.78;
    planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 227.92;
    planets[3].orbitSpeed = 24.07;
    planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 778.57;
    planets[4].orbitSpeed = 13.07;
    planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 1433.5;
    planets[5].orbitSpeed = 9.69;
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 2872.5;
    planets[6].orbitSpeed = 6.81;
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 4495.1;
    planets[7].orbitSpeed = 5.43;
    planets[7].angle = 0.0;
}

void updatePlanetPositions(Planet planets[], double timeStep) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update angle based on time step
        planets[i].angle += (planets[i].orbitSpeed / planets[i].distance) * timeStep;

        // Keep the angle between 0 and 2*PI
        if (planets[i].angle >= 2 * PI) {
            planets[i].angle -= 2 * PI;
        }
    }
}

void printPlanetPositions(Planet planets[]) {
    printf("Planet Positions:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s is at (%.2f, %.2f) million km\n", planets[i].name, x, y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    double timeStep = 0.1; // Simulating 0.1 years per iteration
    int iterations = 100;   // Total iterations for simulation

    initializePlanets(planets);
    
    for (int i = 0; i < iterations; i++) {
        printf("Iteration %d:\n", i + 1);
        printPlanetPositions(planets);
        updatePlanetPositions(planets, timeStep);
        // Delay to simulate time passage, 1 second per iteration
        sleep(1);
    }

    return 0;
}