//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define MAX_NAME_LENGTH 20
#define PI 3.14159265358979323846

typedef struct {
    char name[MAX_NAME_LENGTH];
    double distance; // Average distance from the sun in million km
    double size; // Radius in km
    double angle; // Current angle in degrees for circular orbit
    double speed; // Speed in degrees per day
} Planet;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 57.91; // million km
    planets[0].size = 2439.7; // km
    planets[0].angle = 0.0;
    planets[0].speed = 4.74; // degrees per day

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 108.21; // million km
    planets[1].size = 6051.8; // km
    planets[1].angle = 0.0;
    planets[1].speed = 1.6; // degrees per day

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 149.60; // million km
    planets[2].size = 6371.0; // km
    planets[2].angle = 0.0;
    planets[2].speed = 1.0; // degrees per day

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 227.92; // million km
    planets[3].size = 3389.5; // km
    planets[3].angle = 0.0;
    planets[3].speed = 0.53; // degrees per day

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 778.57; // million km
    planets[4].size = 69911.0; // km
    planets[4].angle = 0.0;
    planets[4].speed = 0.083; // degrees per day

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 1426.73; // million km
    planets[5].size = 58232.0; // km
    planets[5].angle = 0.0;
    planets[5].speed = 0.033; // degrees per day

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 2871.0; // million km
    planets[6].size = 25362.0; // km
    planets[6].angle = 0.0;
    planets[6].speed = 0.012; // degrees per day

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 4495.1; // million km
    planets[7].size = 24622.0; // km
    planets[7].angle = 0.0;
    planets[7].speed = 0.007; // degrees per day
}

void updateOrbitalPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;
        }
    }
}

void printSolarSystem(Planet planets[]) {
    printf("\nSolar System Simulation:\n");
    printf("-------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Distance = %.2f million km, Size = %.2f km, Angle = %.2f degrees\n",
               planets[i].name, planets[i].distance, planets[i].size, planets[i].angle);
    }
    printf("-------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        printSolarSystem(planets);
        updateOrbitalPositions(planets);
        sleep(1); // Pause for 1 second before the next update
    }

    return 0;
}