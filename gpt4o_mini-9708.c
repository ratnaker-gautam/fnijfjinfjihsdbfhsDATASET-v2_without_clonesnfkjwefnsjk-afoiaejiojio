//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: accurate
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define TIME_STEP 0.1 // Time step for each simulation in seconds
#define PI 3.14159

typedef struct {
    char name[20];
    double distance_from_sun; // in million kilometers
    double orbit_radius;       // in million kilometers
    double angle;              // current angle in radians
    double speed;              // degrees per second
} Planet;

// Initialize planets with their properties
void initialize_planets(Planet planets[]) {
    // Sun is not a planet but included for completeness
    strcpy(planets[0].name, "Sun");
    planets[0].distance_from_sun = 0;
    planets[0].orbit_radius = 0;
    planets[0].angle = 0;
    planets[0].speed = 0;

    // Mercury
    strcpy(planets[1].name, "Mercury");
    planets[1].distance_from_sun = 57.91; // in million kilometers
    planets[1].orbit_radius = 57.91;
    planets[1].angle = 0;
    planets[1].speed = 4.74; // km/s

    // Venus
    strcpy(planets[2].name, "Venus");
    planets[2].distance_from_sun = 108.21;
    planets[2].orbit_radius = 108.21;
    planets[2].angle = 0;
    planets[2].speed = 3.5;

    // Earth
    strcpy(planets[3].name, "Earth");
    planets[3].distance_from_sun = 149.60;
    planets[3].orbit_radius = 149.60;
    planets[3].angle = 0;
    planets[3].speed = 2.98;

    // Mars
    strcpy(planets[4].name, "Mars");
    planets[4].distance_from_sun = 227.94;
    planets[4].orbit_radius = 227.94;
    planets[4].angle = 0;
    planets[4].speed = 2.41;

    // Jupiter
    strcpy(planets[5].name, "Jupiter");
    planets[5].distance_from_sun = 778.57;
    planets[5].orbit_radius = 778.57;
    planets[5].angle = 0;
    planets[5].speed = 1.31;

    // Saturn
    strcpy(planets[6].name, "Saturn");
    planets[6].distance_from_sun = 1439.42;
    planets[6].orbit_radius = 1439.42;
    planets[6].angle = 0;
    planets[6].speed = 0.97;

    // Uranus
    strcpy(planets[7].name, "Uranus");
    planets[7].distance_from_sun = 2870.99;
    planets[7].orbit_radius = 2870.99;
    planets[7].angle = 0;
    planets[7].speed = 0.68;
}

// Function to simulate the positions of the planets
void simulate_planets(Planet planets[]) {
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printf("Simulation Step %d:\n", step + 1);
        for (int i = 0; i < NUM_PLANETS; i++) {
            // Only update angle for planets (skip the sun)
            if (i > 0) {
                planets[i].angle += (planets[i].speed * TIME_STEP / 3600); // Convert speed to radians
                if (planets[i].angle >= 2 * PI) {
                    planets[i].angle -= 2 * PI; // Keep angle in range
                }
            }

            // Output position of planet
            double x = planets[i].orbit_radius * cos(planets[i].angle);
            double y = planets[i].orbit_radius * sin(planets[i].angle);
            printf("%s: Position (%.2f, %.2f) million km\n", 
                    planets[i].name, x, y);
        }
        printf("\n");
        sleep(1); // Sleep for a second to simulate real time
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    simulate_planets(planets);
    return 0;
}