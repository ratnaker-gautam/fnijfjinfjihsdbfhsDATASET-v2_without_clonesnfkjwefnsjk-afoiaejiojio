//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_G 1.0 // Gravitational constant for Sun's attraction

typedef struct {
    char name[20];
    double distance;    // Distance from the Sun in AU (astronomical units)
    double radius;      // Radius of the planet in km
    double angle;       // Current angle in orbit (in degrees)
    double orbitalSpeed; // Speed in degrees per tick
    double mass;        // Mass of the planet in kg
} Planet;

void initPlanets(Planet planets[]) {
    // Initialize each planet's properties
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 0.39;
    planets[0].radius = 2439.7;
    planets[0].orbitalSpeed = 4.74;
    planets[0].mass = 3.285e23;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 0.72;
    planets[1].radius = 6051.8;
    planets[1].orbitalSpeed = 3.50;
    planets[1].mass = 4.867e24;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 1.00;
    planets[2].radius = 6371.0;
    planets[2].orbitalSpeed = 2.98;
    planets[2].mass = 5.972e24;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 1.52;
    planets[3].radius = 3389.5;
    planets[3].orbitalSpeed = 2.41;
    planets[3].mass = 6.417e23;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 5.20;
    planets[4].radius = 69911.0;
    planets[4].orbitalSpeed = 1.31;
    planets[4].mass = 1.898e27;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 9.58;
    planets[5].radius = 58232.0;
    planets[5].orbitalSpeed = 0.97;
    planets[5].mass = 5.683e26;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 19.22;
    planets[6].radius = 25362.0;
    planets[6].orbitalSpeed = 0.68;
    planets[6].mass = 8.681e25;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 30.07;
    planets[7].radius = 24622.0;
    planets[7].orbitalSpeed = 0.54;
    planets[7].mass = 1.024e26;
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].orbitalSpeed;
        if (planets[i].angle >= 360.0)
            planets[i].angle -= 360.0; // Reset angle after a full orbit
    }
}

void displaySolarSystem(Planet planets[]) {
    printf("Current Positions of Planets in the Solar System:\n\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Display planet name, distance from Sun, and current angle
        printf("%s: Distance = %.2f AU, Angle = %.2f degrees\n", 
               planets[i].name, planets[i].distance, planets[i].angle);
    }
    printf("\n\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initPlanets(planets);

    while (1) {
        displaySolarSystem(planets);
        updatePlanetPositions(planets);

        // Sleep for 1 second to simulate time passage
        sleep(1);
    }

    return 0;
}