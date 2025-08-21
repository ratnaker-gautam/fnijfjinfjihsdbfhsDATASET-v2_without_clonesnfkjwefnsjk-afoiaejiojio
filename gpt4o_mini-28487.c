//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

// Constants
#define NUM_PLANETS 8
#define STEP_TIME 1.0  // Seconds per simulation step

// Structure representing a planet
typedef struct {
    char name[20];
    double radius;       // Radius in kilometers
    double distance;     // Distance from the Sun in kilometers
    double speed;        // Orbital speed in km/s
    double angle;        // Current angle in degrees
} Planet;

// Function declarations
void initializePlanets(Planet planets[]);
void updatePlanetPositions(Planet planets[], double time);
void printPlanetPositions(const Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    double simulationTime = 0.0;
    int totalSimulationSteps = 60; // Total number of simulation steps

    initializePlanets(planets);

    for (int i = 0; i < totalSimulationSteps; i++) {
        updatePlanetPositions(planets, STEP_TIME);
        printPlanetPositions(planets);
        simulationTime += STEP_TIME;
        usleep(500000); // Sleep for half a second for better visualization
    }

    return 0;
}

// Function to initialize planets with arbitrary values
void initializePlanets(Planet planets[]) {
    // Initializing each planet
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].radius = 2439.7;
    planets[0].distance = 57909176;
    planets[0].speed = 47.87;
    planets[0].angle = 0.0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].radius = 6051.8;
    planets[1].distance = 108208000;
    planets[1].speed = 35.02;
    planets[1].angle = 0.0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].radius = 6371.0;
    planets[2].distance = 149598262;
    planets[2].speed = 29.78;
    planets[2].angle = 0.0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].radius = 3389.5;
    planets[3].distance = 227943824;
    planets[3].speed = 24.07;
    planets[3].angle = 0.0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].radius = 69911.0;
    planets[4].distance = 778340821;
    planets[4].speed = 13.07;
    planets[4].angle = 0.0;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].radius = 58232.0;
    planets[5].distance = 1426666422;
    planets[5].speed = 9.69;
    planets[5].angle = 0.0;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].radius = 25362.0;
    planets[6].distance = 2870658186;
    planets[6].speed = 6.81;
    planets[6].angle = 0.0;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].radius = 24622.0;
    planets[7].distance = 4498396441;
    planets[7].speed = 5.43;
    planets[7].angle = 0.0;
}

// Function to update the positions of the planets based on their speeds
void updatePlanetPositions(Planet planets[], double time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].speed * time) / (planets[i].distance / 2.0) * (180.0 / M_PI); // Convert to degrees
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Keep the angle in 0-360 range
        }
    }
}

// Function to print the current positions of the planets
void printPlanetPositions(const Planet planets[]) {
    printf("\nCurrent Positions of Planets (Degrees around the Sun):\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Angle = %.2f degrees\n", planets[i].name, planets[i].angle);
    }
}