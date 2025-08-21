//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define TIME_ACCELERATION 0.1
#define G 0.1 // Gravitational constant for simulation

typedef struct {
    char name[20];
    double distance; // Distance from the Sun
    double speed; // Orbital speed
    double angle; // Current angle in orbit
} Planet;

void initialize_planets(Planet planets[]);
void update_orbit(Planet *planet);
void display_status(Planet planets[], int step);
void simulate(Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    simulate(planets);
    return 0;
}

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 0.39;
    planets[0].speed = 47.87;
    planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 0.72;
    planets[1].speed = 35.02;
    planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 1.00;
    planets[2].speed = 29.78;
    planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 1.52;
    planets[3].speed = 24.07;
    planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 5.20;
    planets[4].speed = 13.07;
    planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 9.58;
    planets[5].speed = 9.69;
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 19.22;
    planets[6].speed = 6.81;
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 30.05;
    planets[7].speed = 5.43;
    planets[7].angle = 0.0;
}

void update_orbit(Planet *planet) {
    planet->angle += (planet->speed / planet->distance) * TIME_ACCELERATION;
    if (planet->angle > 2 * M_PI) {
        planet->angle -= 2 * M_PI;
    }
}

void display_status(Planet planets[], int step) {
    printf("%-10s %-15s %-10s %-10s\n", "Step", "Planet", "Distance", "Angle");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%-10d %-15s %-10.2f %.2f\n", step, planets[i].name, planets[i].distance, planets[i].angle);
    }
    printf("\n");
    usleep(500000); // Wait for half a second before next update
}

void simulate(Planet planets[]) {
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printf("Step %d\n", step);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_orbit(&planets[i]);
        }
        display_status(planets, step);
    }
}