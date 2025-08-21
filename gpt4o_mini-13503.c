//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PLANETS 8
#define MAX_NAME_LEN 20
#define TIME_STEP 1000 // in milliseconds

typedef struct {
    char name[MAX_NAME_LEN];
    float distance; // distance from sun
    float speed; // speed of the planet
    float angle; // current angle in orbit
} Planet;

void initializePlanets(Planet *planets) {
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 57.91;
    planets[0].speed = 47.87;
    planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 108.21;
    planets[1].speed = 35.02;
    planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 149.60;
    planets[2].speed = 29.78;
    planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 227.92;
    planets[3].speed = 24.07;
    planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 778.57;
    planets[4].speed = 13.07;
    planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 1433.5;
    planets[5].speed = 9.69;
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 2872.5;
    planets[6].speed = 6.81;
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 4495.1;
    planets[7].speed = 5.43;
    planets[7].angle = 0.0;
}

void updateOrbits(Planet *planets) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].angle += planets[i].speed / 60; // Increment angle based on speed
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Keep angle in 0-359 range
        }
    }
}

void displaySolarSystem(const Planet *planets) {
    printf("\nThe Cosmic Dance of the Celestial Lovers:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%s: Distance from Sun: %.2f million km, Position Angle: %.2f°\n",
               planets[i].name, planets[i].distance, planets[i].angle);
    }
    printf("------------------------------------------------\n");
}

int main() {
    Planet planets[MAX_PLANETS];
    initializePlanets(planets);

    while (1) {
        displaySolarSystem(planets);
        updateOrbits(planets);
        usleep(TIME_STEP * 1000); // Sleep for the time step
    }

    return 0;
}