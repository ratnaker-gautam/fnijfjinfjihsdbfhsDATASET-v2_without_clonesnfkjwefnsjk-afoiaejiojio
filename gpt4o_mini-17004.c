//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define MAX_CELESTIAL_BODIES 10
#define PI 3.14159265359

typedef struct {
    char name[20];
    double distance; // distance from sun in arbitrary units
    double speed;    // speed of orbiting
    double angle;    // current angle in the orbit
} CelestialBody;

void initializeCelestialBodies(CelestialBody bodies[]) {
    // Initializing celestial bodies
    snprintf(bodies[0].name, sizeof(bodies[0].name), "Mercury");
    bodies[0].distance = 0.39;
    bodies[0].speed = 2.0; // arbitrary speed
    bodies[0].angle = 0;

    snprintf(bodies[1].name, sizeof(bodies[1].name), "Venus");
    bodies[1].distance = 0.72;
    bodies[1].speed = 1.6;
    bodies[1].angle = 0;

    snprintf(bodies[2].name, sizeof(bodies[2].name), "Earth");
    bodies[2].distance = 1.0;
    bodies[2].speed = 1.0;
    bodies[2].angle = 0;

    snprintf(bodies[3].name, sizeof(bodies[3].name), "Mars");
    bodies[3].distance = 1.52;
    bodies[3].speed = 0.8;
    bodies[3].angle = 0;

    snprintf(bodies[4].name, sizeof(bodies[4].name), "Jupiter");
    bodies[4].distance = 5.2;
    bodies[4].speed = 0.4;
    bodies[4].angle = 0;

    snprintf(bodies[5].name, sizeof(bodies[5].name), "Saturn");
    bodies[5].distance = 9.58;
    bodies[5].speed = 0.3;
    bodies[5].angle = 0;

    snprintf(bodies[6].name, sizeof(bodies[6].name), "Uranus");
    bodies[6].distance = 19.22;
    bodies[6].speed = 0.2;
    bodies[6].angle = 0;

    snprintf(bodies[7].name, sizeof(bodies[7].name), "Neptune");
    bodies[7].distance = 30.07;
    bodies[7].speed = 0.15;
    bodies[7].angle = 0;

    // Initialize a couple more celestial bodies
    snprintf(bodies[8].name, sizeof(bodies[8].name), "Pluto");
    bodies[8].distance = 39.48;
    bodies[8].speed = 0.1;
    bodies[8].angle = 0;

    snprintf(bodies[9].name, sizeof(bodies[9].name), "Eris");
    bodies[9].distance = 96.3;
    bodies[9].speed = 0.05;
    bodies[9].angle = 0;
}

void updateOrbits(CelestialBody bodies[]) {
    for (int i = 0; i < MAX_CELESTIAL_BODIES; i++) {
        bodies[i].angle += bodies[i].speed;
        if (bodies[i].angle >= 360.0) {
            bodies[i].angle -= 360.0; // Keep angle in bounds
        }
    }
}

void displayPositions(CelestialBody bodies[]) {
    system("clear"); // Clear the console
    printf("Solar System Simulation\n");
    for (int i = 0; i < MAX_CELESTIAL_BODIES; i++) {
        double x = bodies[i].distance * cos(bodies[i].angle * PI / 180);
        double y = bodies[i].distance * sin(bodies[i].angle * PI / 180);
        printf("%s: (%.2f, %.2f)\n", bodies[i].name, x, y);
    }
    printf("\nPress Ctrl+C to exit...\n");
}

int main() {
    CelestialBody bodies[MAX_CELESTIAL_BODIES];
    initializeCelestialBodies(bodies);

    while (1) {
        updateOrbits(bodies);
        displayPositions(bodies);
        usleep(500000); // Sleep for 0.5 seconds
    }
    
    return 0;
}