//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define TICK_INTERVAL 0.1 // Time interval in years
#define AU 149597870.7    // Astronomical Unit in kilometers

typedef struct {
    char *name;
    double distanceFromSun; // in AU
    double orbitalPeriod;   // in years
    double currentAngle;    // in radians
} Planet;

void initializePlanets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 0.39, 0.241, 0.0};
    planets[1] = (Planet){"Venus", 0.72, 0.615, 0.0};
    planets[2] = (Planet){"Earth", 1.0, 1.0, 0.0};
    planets[3] = (Planet){"Mars", 1.52, 1.881, 0.0};
    planets[4] = (Planet){"Jupiter", 5.2, 11.86, 0.0};
    planets[5] = (Planet){"Saturn", 9.58, 29.46, 0.0};
    planets[6] = (Planet){"Uranus", 19.18, 84.01, 0.0};
    planets[7] = (Planet){"Neptune", 30.07, 164.8, 0.0};
}

void updatePlanets(Planet planets[], double tick) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].currentAngle += (2 * M_PI / planets[i].orbitalPeriod) * tick;
        if (planets[i].currentAngle >= 2 * M_PI) {
            planets[i].currentAngle -= 2 * M_PI;
        }
    }
}

void drawSolarSystem(Planet planets[]) {
    printf("\nSolar System Simulation:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distanceFromSun * AU * cos(planets[i].currentAngle);
        double y = planets[i].distanceFromSun * AU * sin(planets[i].currentAngle);
        printf("%s: Position (%.2f km, %.2f km)\n", planets[i].name, x, y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    double simulationTime = 0.0;
    while (simulationTime <= 100.0) { // Simulate for 100 years
        updatePlanets(planets, TICK_INTERVAL);
        drawSolarSystem(planets);
        simulationTime += TICK_INTERVAL;
        printf("-------------------------------------\n");
        usleep(500000); // Pause for half a second to make it viewable
    }

    return 0;
}