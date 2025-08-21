//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define TIME_STEP 0.1 // in years

typedef struct {
    char name[20];
    double distance; // Distance from the sun in million km
    double speed;    // Orbital speed in km/year
    double angle;    // Current angle in radians
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planet properties (distance, speed)
    // Distances are in million km, speeds are simplified
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 57.91;
    planets[0].speed = 47.87;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 108.2;
    planets[1].speed = 35.02;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 149.6;
    planets[2].speed = 29.78;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 227.9;
    planets[3].speed = 24.07;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 778.5;
    planets[4].speed = 13.07;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 1427;
    planets[5].speed = 9.69;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 2871;
    planets[6].speed = 6.81;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 4495;
    planets[7].speed = 5.43;
}

void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].speed * TIME_STEP) / planets[i].distance; // radians per time step
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Keep angle within [0, 2π]
        }
    }
}

void displayPositions(Planet planets[]) {
    printf("\nCurrent positions of celestial bodies:\n");
    printf("Planet\t\tDistance (M km)\tAngle (Degrees)\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s\t\t%.2f\t\t%.2f\n", planets[i].name, planets[i].distance, planets[i].angle * (180.0 / M_PI));
        printf("Position: (%.2f, %.2f)\n", x, y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        displayPositions(planets);
        updatePlanets(planets);
        printf("Step %d completed...\n\n", step + 1);
        sleep(1); // Pause for 1 second before the next step
    }

    return 0;
}