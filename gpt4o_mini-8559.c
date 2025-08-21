//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: mind-bending
#include <stdio.h>
#include <unistd.h>
#include <math.h>
#include <stdlib.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 3
#define ORBIT_RADIUS_MULTIPLIER 5
#define SLEEP_DURATION 100000 // microseconds

typedef struct {
    char *name;
    int radius;
    float distanceFromSun;
    float angle; // radians
} Planet;

Planet planets[NUM_PLANETS] = {
    {"Mercury", 1, 3 * ORBIT_RADIUS_MULTIPLIER, 0.0},
    {"Venus", 2, 4 * ORBIT_RADIUS_MULTIPLIER, 0.0},
    {"Earth", 2, 5 * ORBIT_RADIUS_MULTIPLIER, 0.0},
    {"Mars", 2, 7 * ORBIT_RADIUS_MULTIPLIER, 0.0},
    {"Jupiter", 4, 10 * ORBIT_RADIUS_MULTIPLIER, 0.0},
    {"Saturn", 4, 12 * ORBIT_RADIUS_MULTIPLIER, 0.0},
    {"Uranus", 3, 14 * ORBIT_RADIUS_MULTIPLIER, 0.0},
    {"Neptune", 3, 16 * ORBIT_RADIUS_MULTIPLIER, 0.0}
};

void drawSolarSystem() {
    system("clear");
    int x, y;

    for (int i = 0; i < 21; i++) {
        for (int j = 0; j < 41; j++) {
            x = j - 20;
            y = 10 - i;

            if (x * x + y * y == SUN_RADIUS * SUN_RADIUS) {
                printf("\033[0;33mO\033[0m"); // Sun in yellow
            } else {
                int planet_found = 0;
                for (int k = 0; k < NUM_PLANETS; k++) {
                    float px = cos(planets[k].angle) * planets[k].distanceFromSun;
                    float py = sin(planets[k].angle) * planets[k].distanceFromSun;
                    if ((int)(x - px) * (int)(x - px) + (int)(y - py) * (int)(y - py) < planets[k].radius * planets[k].radius) {
                        printf("\033[0;%dm*\033[0m", 31 + k); // Color planets based on their index
                        planet_found = 1;
                        break;
                    }
                }
                if (!planet_found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void updatePlanets() {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (0.01 * (i + 1)); // Different speeds for each planet
    }
}

int main() {
    while(1) {
        drawSolarSystem();
        updatePlanets();
        usleep(SLEEP_DURATION);
    }
    return 0;
}