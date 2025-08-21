//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float distance;  // Distance from the sun in km
    float speed;     // Orbit speed in km/s
    float angle;     // Current angle in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    // Cyberpunk Solar System scenery
    snprintf(planets[0].name, MAX_NAME_LENGTH, "Mercury");
    planets[0].distance = 57900000;   // km
    planets[0].speed = 47.87;          // km/s
    planets[0].angle = 0;

    snprintf(planets[1].name, MAX_NAME_LENGTH, "Venus");
    planets[1].distance = 108200000;   // km
    planets[1].speed = 35.02;          // km/s
    planets[1].angle = 0;

    snprintf(planets[2].name, MAX_NAME_LENGTH, "Earth");
    planets[2].distance = 149600000;   // km
    planets[2].speed = 29.78;          // km/s
    planets[2].angle = 0;

    snprintf(planets[3].name, MAX_NAME_LENGTH, "Mars");
    planets[3].distance = 227900000;   // km
    planets[3].speed = 24.07;          // km/s
    planets[3].angle = 0;

    snprintf(planets[4].name, MAX_NAME_LENGTH, "Jupiter");
    planets[4].distance = 778600000;   // km
    planets[4].speed = 13.07;          // km/s
    planets[4].angle = 0;

    snprintf(planets[5].name, MAX_NAME_LENGTH, "Saturn");
    planets[5].distance = 1433500000;  // km
    planets[5].speed = 9.69;           // km/s
    planets[5].angle = 0;

    snprintf(planets[6].name, MAX_NAME_LENGTH, "Uranus");
    planets[6].distance = 2872500000;  // km
    planets[6].speed = 6.81;           // km/s
    planets[6].angle = 0;

    snprintf(planets[7].name, MAX_NAME_LENGTH, "Neptune");
    planets[7].distance = 4495100000;  // km
    planets[7].speed = 5.43;           // km/s
    planets[7].angle = 0;
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update angle based on speed
        planets[i].angle += (planets[i].speed / 10000); // Speed affects angle change
        if (planets[i].angle > 360) {
            planets[i].angle -= 360;
        }
    }
}

void drawSolarSystem(Planet planets[]) {
    system("clear");  // Clear terminal for a refreshing view
    printf("=== Cyberpunk Solar System ===\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("Distance from Sun: %.2f km\n", planets[i].distance);
        printf("Current Angle: %.2f degrees\n", planets[i].angle);
        printf("Orbiting Speed: %.2f km/s\n\n", planets[i].speed);
    }

    printf("================================\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        drawSolarSystem(planets);
        updatePlanetPositions(planets);
        usleep(1000000);  // Sleep for 1 second
    }

    return 0;
}