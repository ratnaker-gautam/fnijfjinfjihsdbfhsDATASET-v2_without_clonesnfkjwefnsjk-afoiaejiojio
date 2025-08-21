//Gemma-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 8

typedef struct Planet {
    char name[20];
    double mass;
    double distance;
    double orbitalSpeed;
    double rotationSpeed;
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 0.055, 59.2, 29.7, 0.0},
    {"Venus", 0.815, 67.2, 24.0, 0.0},
    {"Earth", 1.0, 93.0, 29.8, 0.0},
    {"Mars", 0.643, 248.0, 24.0, 0.0},
    {"Jupiter", 5.972, 5.20, 13.8, 0.0},
    {"Saturn", 5.828, 9.54, 9.6, 0.0},
    {"Uranus", 1.058, 29.5, 6.8, 0.0},
    {"Neptune", 1.033, 44.3, 6.1, 0.0}
};

void draw_solar_system(void) {
    int i;

    for (i = 0; i < NUM_PLANETS; i++) {
        printf("%s is at a distance of %.2f AU from the Sun.\n", planets[i].name, planets[i].distance);
    }

    printf("The planets are orbiting the Sun at speeds of:");

    for (i = 0; i < NUM_PLANETS; i++) {
        printf(" %s: %.2f km/s.\n", planets[i].name, planets[i].orbitalSpeed);
    }

    printf("The planets are rotating at speeds of:");

    for (i = 0; i < NUM_PLANETS; i++) {
        printf(" %s: %.2f deg/s.\n", planets[i].name, planets[i].rotationSpeed);
    }
}

int main() {
    draw_solar_system();

    return 0;
}