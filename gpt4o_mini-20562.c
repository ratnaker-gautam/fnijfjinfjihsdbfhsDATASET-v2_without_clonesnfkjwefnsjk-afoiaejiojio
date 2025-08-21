//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define NUM_CELESTIAL_BODIES 9
#define SUN_RADIUS 10
#define SCALE 50000  // Let's say 1 Unit = 50000 km for the simulation
#define TIME_STEP 0.1  // Time step in seconds

typedef struct {
    char name[20];
    double distance; // Distance from the sun in km
    double radius;   // In km
    double orbit_speed; // Speed in radians per second
    double angle;    // Current angle in radians
} CelestialBody;

void initializeSolarSystem(CelestialBody solarSystem[]) {
    // Sun
    strcpy(solarSystem[0].name, "Sun");
    solarSystem[0].distance = 0;
    solarSystem[0].radius = SUN_RADIUS * SCALE;
    solarSystem[0].orbit_speed = 0; 
    solarSystem[0].angle = 0;

    // Mercury
    strcpy(solarSystem[1].name, "Mercury");
    solarSystem[1].distance = 58000000; // in km
    solarSystem[1].radius = 2439; // km
    solarSystem[1].orbit_speed = 0.000241; // radians/sec
    solarSystem[1].angle = 0;

    // Venus
    strcpy(solarSystem[2].name, "Venus");
    solarSystem[2].distance = 108200000; // in km
    solarSystem[2].radius = 6051; // km
    solarSystem[2].orbit_speed = 0.000186; // radians/sec
    solarSystem[2].angle = 0;

    // Earth
    strcpy(solarSystem[3].name, "Earth");
    solarSystem[3].distance = 149600000; // in km
    solarSystem[3].radius = 6371; // km
    solarSystem[3].orbit_speed = 0.000173; // radians/sec
    solarSystem[3].angle = 0;

    // Mars
    strcpy(solarSystem[4].name, "Mars");
    solarSystem[4].distance = 227900000; // in km
    solarSystem[4].radius = 3389; // km
    solarSystem[4].orbit_speed = 0.000144; // radians/sec
    solarSystem[4].angle = 0;

    // Jupiter
    strcpy(solarSystem[5].name, "Jupiter");
    solarSystem[5].distance = 778500000; // in km
    solarSystem[5].radius = 69911; // km
    solarSystem[5].orbit_speed = 0.000064; // radians/sec
    solarSystem[5].angle = 0;

    // Saturn
    strcpy(solarSystem[6].name, "Saturn");
    solarSystem[6].distance = 1433500000; // in km
    solarSystem[6].radius = 58232; // km
    solarSystem[6].orbit_speed = 0.000035; // radians/sec
    solarSystem[6].angle = 0;

    // Uranus
    strcpy(solarSystem[7].name, "Uranus");
    solarSystem[7].distance = 2872500000; // in km
    solarSystem[7].radius = 25362; // km
    solarSystem[7].orbit_speed = 0.000024; // radians/sec
    solarSystem[7].angle = 0;

    // Neptune
    strcpy(solarSystem[8].name, "Neptune");
    solarSystem[8].distance = 4495100000; // in km
    solarSystem[8].radius = 24622; // km
    solarSystem[8].orbit_speed = 0.000017; // radians/sec
    solarSystem[8].angle = 0;
}

void updatePositions(CelestialBody solarSystem[], double deltaTime) {
    for (int i = 1; i < NUM_CELESTIAL_BODIES; i++) { // skip the sun
        solarSystem[i].angle += solarSystem[i].orbit_speed * deltaTime;
        if (solarSystem[i].angle >= 2 * PI) {
            solarSystem[i].angle -= 2 * PI;
        }
    }
}

void displaySolarSystem(CelestialBody solarSystem[]) {
    system("clear"); // Clear the terminal
    printf("\n--- Simulation of the Solar System ---\n");
    printf("////////////////////////////////////////////////\n");
    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        double x = solarSystem[i].distance * cos(solarSystem[i].angle) / SCALE;
        double y = solarSystem[i].distance * sin(solarSystem[i].angle) / SCALE;

        printf("%s: X=%.2f, Y=%.2f, Radius=%.2f km\n", 
            solarSystem[i].name, x, y, solarSystem[i].radius);
    }
    printf("////////////////////////////////////////////////\n");
}

int main() {
    CelestialBody solarSystem[NUM_CELESTIAL_BODIES];
    initializeSolarSystem(solarSystem);

    while (1) {
        updatePositions(solarSystem, TIME_STEP);
        displaySolarSystem(solarSystem);
        usleep(500000); // sleep for 0.5 seconds
    }

    return 0;
}