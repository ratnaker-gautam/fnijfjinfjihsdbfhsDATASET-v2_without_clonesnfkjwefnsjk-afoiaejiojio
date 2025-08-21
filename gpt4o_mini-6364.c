//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_CELestial_BODIES 8
#define TIME_STEP 1
#define SUN_RADIUS 10
#define PLANET_RADIUS 1
#define ORBIT_DISTANCE_MULTIPLIER 15

typedef struct {
    char name[20];
    double distance; // in arbitrary units
    double angle;    // in radians
    double speed;    // in radians per time step
} CelestialBody;

void initializeSolarSystem(CelestialBody solarSystem[]) {
    // Initialize solar system with the planets
    strcpy(solarSystem[0].name, "Mercury");
    solarSystem[0].distance = 1 * ORBIT_DISTANCE_MULTIPLIER;
    solarSystem[0].angle = 0;
    solarSystem[0].speed = 0.24;

    strcpy(solarSystem[1].name, "Venus");
    solarSystem[1].distance = 2 * ORBIT_DISTANCE_MULTIPLIER;
    solarSystem[1].angle = 0;
    solarSystem[1].speed = 0.615;

    strcpy(solarSystem[2].name, "Earth");
    solarSystem[2].distance = 3 * ORBIT_DISTANCE_MULTIPLIER;
    solarSystem[2].angle = 0;
    solarSystem[2].speed = 1;

    strcpy(solarSystem[3].name, "Mars");
    solarSystem[3].distance = 4 * ORBIT_DISTANCE_MULTIPLIER;
    solarSystem[3].angle = 0;
    solarSystem[3].speed = 0.53;

    strcpy(solarSystem[4].name, "Jupiter");
    solarSystem[4].distance = 5 * ORBIT_DISTANCE_MULTIPLIER;
    solarSystem[4].angle = 0;
    solarSystem[4].speed = 0.083;

    strcpy(solarSystem[5].name, "Saturn");
    solarSystem[5].distance = 6 * ORBIT_DISTANCE_MULTIPLIER;
    solarSystem[5].angle = 0;
    solarSystem[5].speed = 0.034;

    strcpy(solarSystem[6].name, "Uranus");
    solarSystem[6].distance = 7 * ORBIT_DISTANCE_MULTIPLIER;
    solarSystem[6].angle = 0;
    solarSystem[6].speed = 0.012;

    strcpy(solarSystem[7].name, "Neptune");
    solarSystem[7].distance = 8 * ORBIT_DISTANCE_MULTIPLIER;
    solarSystem[7].angle = 0;
    solarSystem[7].speed = 0.006;
}

void updateCelestialBodies(CelestialBody solarSystem[]) {
    for (int i = 0; i < NUM_CELestial_BODIES; i++) {
        solarSystem[i].angle += solarSystem[i].speed * TIME_STEP;
        if (solarSystem[i].angle > 2 * M_PI) {
            solarSystem[i].angle -= 2 * M_PI;
        }
    }
}

void drawSolarSystem(CelestialBody solarSystem[]) {
    printf("\x1b[H\x1b[J"); // Clear terminal
    int i, j;

    // Draw sun
    printf("Sun (Radius: %d)\n", SUN_RADIUS);
    for (i = -SUN_RADIUS; i <= SUN_RADIUS; i++) {
        for (j = -SUN_RADIUS; j <= SUN_RADIUS; j++) {
            if (i * i + j * j <= SUN_RADIUS * SUN_RADIUS) {
                printf("o");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Draw planets
    for (i = 0; i < NUM_CELestial_BODIES; i++) {
        int x = (int)(solarSystem[i].distance * cos(solarSystem[i].angle));
        int y = (int)(solarSystem[i].distance * sin(solarSystem[i].angle));
        
        printf("%s is at (%d, %d)\n", solarSystem[i].name, x, y);
    }
}

int main() {
    CelestialBody solarSystem[NUM_CELestial_BODIES];
    initializeSolarSystem(solarSystem);

    while (1) {
        drawSolarSystem(solarSystem);
        updateCelestialBodies(solarSystem);
        sleep(1); // Sleep for a second before the next update
    }

    return 0;
}