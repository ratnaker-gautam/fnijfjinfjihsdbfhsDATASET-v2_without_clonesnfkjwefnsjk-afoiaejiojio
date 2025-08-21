//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define ORBIT_RADIUS_FACTOR 50  // Just for scaling down to console representation
#define PI 3.14159265

typedef struct {
    char *name;
    double distanceFromSun;    // in millions of kilometers
    double orbitSpeed;         // in degrees per day
    double angle;              // current angle in orbit
} Planet;

void initializePlanets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 57.91, 4.74, 0.0};
    planets[1] = (Planet){"Venus", 108.2, 1.96, 0.0};
    planets[2] = (Planet){"Earth", 149.6, 1.0, 0.0};
    planets[3] = (Planet){"Mars", 227.9, 0.53, 0.0};
    planets[4] = (Planet){"Jupiter", 778.6, 0.08, 0.0};
    planets[5] = (Planet){"Saturn", 1433.5, 0.03, 0.0};
    planets[6] = (Planet){"Uranus", 2872.5, 0.01, 0.0};
    planets[7] = (Planet){"Neptune", 4495.1, 0.006, 0.0};
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].orbitSpeed;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;  // Reset angle after full rotation
        }
    }
}

void drawSolarSystem(Planet planets[], int frame) {
    // Clear screen based on OS (Unix-like)
    printf("\033[H\033[J");

    printf("Frame: %d\n", frame);
    printf("\n                      * \n");
    printf("                 *   Sun   *\n");
    printf("                      * \n");
    printf("\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        int distance = (int)(planets[i].distanceFromSun / ORBIT_RADIUS_FACTOR);
        int posX = (int)(cos(planets[i].angle * PI / 180.0) * distance);
        int posY = (int)(sin(planets[i].angle * PI / 180.0) * distance);
        
        // Drawing the planet
        printf("Planet: %s | Position: (%d, %d)\n", planets[i].name, posX, posY);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    int frames = 100; // Number of frames to simulate
    for (int frame = 0; frame < frames; frame++) {
        updatePlanetPositions(planets);
        drawSolarSystem(planets, frame);
        usleep(1000000); // Sleep for 1 second
    }

    return 0;
}