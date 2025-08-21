//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 360
#define DELAY 100000

typedef struct {
    char *name;
    float distance;  // distance from the sun in arbitrary units
    float angle;     // current angle in the orbit
    float speed;     // speed of the orbit
} Planet;

void initializePlanets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 0.4, 0.0, 1.0};
    planets[1] = (Planet){"Venus", 0.72, 0.0, 0.8};
    planets[2] = (Planet){"Earth", 1.0, 0.0, 0.6};
    planets[3] = (Planet){"Mars", 1.52, 0.0, 0.5};
    planets[4] = (Planet){"Jupiter", 5.2, 0.0, 0.2};
    planets[5] = (Planet){"Saturn", 9.58, 0.0, 0.1};
    planets[6] = (Planet){"Uranus", 19.22, 0.0, 0.05};
    planets[7] = (Planet){"Neptune", 30.05, 0.0, 0.03};
}

void updateAngles(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;
        }
    }
}

void drawSolarSystem(Planet planets[]) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < NUM_PLANETS; i++) {
        float x = planets[i].distance * cos(planets[i].angle * M_PI / 180.0);
        float y = planets[i].distance * sin(planets[i].angle * M_PI / 180.0);
        printf("%s: (%.2f, %.2f)\n", planets[i].name, x, y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        drawSolarSystem(planets);
        updateAngles(planets);
        usleep(DELAY); // Create a delay for visualization
    }

    return 0;
}