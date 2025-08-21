//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: calm
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265

typedef struct {
    char name[20];
    double distance; // in millions of km
    double angle;    // in degrees
    double speed;    // degrees per time unit
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planets with their respective distance from the sun and speed
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 57.91; // Influence of solar energy
    planets[0].speed = 4.74; // approx speed in degrees per day
    planets[0].angle = 0.0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 108.2;
    planets[1].speed = 1.97;
    planets[1].angle = 0.0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 149.6;
    planets[2].speed = 1.0;
    planets[2].angle = 0.0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 227.9;
    planets[3].speed = 0.53;
    planets[3].angle = 0.0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 778.5;
    planets[4].speed = 0.084;
    planets[4].angle = 0.0;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 1427;
    planets[5].speed = 0.034;
    planets[5].angle = 0.0;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 2871;
    planets[6].speed = 0.012;
    planets[6].angle = 0.0;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 4497.1;
    planets[7].speed = 0.006;
    planets[7].angle = 0.0;
}

void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update the angle based on the speed of the planet
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0;
        }
    }
}

void displaySolarSystem(const Planet planets[]) {
    printf("\nCurrent Positions of the Planets:\n");
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle * PI / 180);
        double y = planets[i].distance * sin(planets[i].angle * PI / 180);
        printf("%s - Position: (%.2f, %.2f) million km\n", planets[i].name, x, y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    // Simulation loop
    for (int time = 0; time < 100; time++) { // Simulating for a given time period
        displaySolarSystem(planets);
        updatePlanets(planets);
        sleep(1); // Pause for a second before the next update
    }

    return 0;
}