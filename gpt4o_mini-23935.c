//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: portable
#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define NUM_PLANETS 8
#define PI 3.14159265

typedef struct {
    char name[20];
    double distance; // Distance from the Sun in million km
    double radius;   // Radius in km
    double speed;    // Speed in km/h
    double angle;    // Current angle in orbit (in degrees)
} Planet;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 57.91;
    planets[0].radius = 2439.7;
    planets[0].speed = 47400;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 108.2;
    planets[1].radius = 6051.8;
    planets[1].speed = 35000;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 149.6;
    planets[2].radius = 6371.0;
    planets[2].speed = 29780;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 227.9;
    planets[3].radius = 3389.5;
    planets[3].speed = 24070;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 778.5;
    planets[4].radius = 69911;
    planets[4].speed = 13070;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 1433.5;
    planets[5].radius = 58232;
    planets[5].speed = 9680;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 2872.5;
    planets[6].radius = 25362;
    planets[6].speed = 6830;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 4495.1;
    planets[7].radius = 24622;
    planets[7].speed = 5400;
}

void updatePlanets(Planet planets[], double deltaTime) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].speed / planets[i].distance) * deltaTime;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;
        }
    }
}

void printPlanetStatus(Planet planets[]) {
    printf("Planet Status:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Name: %s, Distance from Sun: %.2f million km, Radius: %.2f km, Angle: %.2f degrees\n",
               planets[i].name, planets[i].distance, planets[i].radius, planets[i].angle);
    }
    printf("\n");
}

void simulateSolarSystem() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    double deltaTime = 1.0; // Simulate one hour
    int simulationTimeInHours = 24; // Run the simulation for 1 day

    for (int hour = 0; hour < simulationTimeInHours; hour++) {
        updatePlanets(planets, deltaTime);
        printPlanetStatus(planets);
        usleep(500000); // Sleep for half a second to slow down output
    }
}

int main() {
    printf("Simulating the Solar System...\n");
    simulateSolarSystem();
    return 0;
}