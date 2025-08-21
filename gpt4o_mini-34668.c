//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define GRAVITATIONAL_CONSTANT 6.67430e-11

typedef struct {
    char name[20];
    double mass; // in kg
    double distance; // in meters from the sun
    double orbit_radius; // in meters, you may consider this for circular motion
    double velocity; // in m/s
    double angle; // current angle in radians
} Planet;

void initialize_planets(Planet planets[]) {
    // Consider the sun to have a monumental mass compared to the planets
    strcpy(planets[0].name, "Mercury");
    planets[0].mass = 3.285e23;
    planets[0].distance = 5.791e10;
    planets[0].velocity = 47.87;
    planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].mass = 4.867e24;
    planets[1].distance = 1.082e11;
    planets[1].velocity = 35.02;
    planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].mass = 5.972e24;
    planets[2].distance = 1.496e11;
    planets[2].velocity = 29.78;
    planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].mass = 6.417e23;
    planets[3].distance = 2.279e11;
    planets[3].velocity = 24.077;
    planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].distance = 7.785e11;
    planets[4].velocity = 13.07;
    planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].mass = 5.683e26;
    planets[5].distance = 1.427e12;
    planets[5].velocity = 9.69;
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].mass = 8.681e25;
    planets[6].distance = 2.871e12;
    planets[6].velocity = 6.81;
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].mass = 1.024e26;
    planets[7].distance = 4.495e12;
    planets[7].velocity = 5.43;
    planets[7].angle = 0.0;
}

void simulate_orbit(Planet planets[]) {
    double time_step = 2 * M_PI / SIMULATION_STEPS; // One full orbit in 100 simulation steps
    printf("Commencing the celestial ballet...\n");

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            planets[i].angle += planets[i].velocity * time_step / planets[i].distance;
            // Keep angles within the range of 0 to 2*PI to avoid overflow
            if (planets[i].angle > 2 * M_PI) {
                planets[i].angle -= 2 * M_PI;
            }
            printf("%s is positioned at angle: %.2f radians.\n", planets[i].name, planets[i].angle);
        }
        printf("End of step %d---------------------------------\n", step + 1);
    }
}

int main() {
    Planet planets[NUM_PLANETS];

    printf("The curious case of celestial bodies in motion:\n");
    initialize_planets(planets);
    simulate_orbit(planets);

    printf("The mystery of their motion unraveled successfully.\n");
    return 0;
}