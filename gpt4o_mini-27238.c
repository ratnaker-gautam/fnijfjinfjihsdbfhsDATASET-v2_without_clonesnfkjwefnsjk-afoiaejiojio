//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 3
#define TIME_STEP 1 // seconds

typedef struct {
    double mass; // in kg
    double position[2]; // x and y position in meters
    double velocity[2]; // x and y velocity in meters per second
} Planet;

void initializePlanets(Planet *planets) {
    planets[0].mass = 5.972e24; // Earth
    planets[0].position[0] = 0; // x position
    planets[0].position[1] = 0; // y position
    planets[0].velocity[0] = 0; 
    planets[0].velocity[1] = 0;

    planets[1].mass = 7.348e22; // Moon
    planets[1].position[0] = 3.844e8; // x position (approx distance from Earth)
    planets[1].position[1] = 0; // y position
    planets[1].velocity[0] = 0; 
    planets[1].velocity[1] = 1022; // Velocity tangent to the path

    planets[2].mass = 1.898e27; // Jupiter
    planets[2].position[0] = 7.785e11; // x position (approx distance from the Sun)
    planets[2].position[1] = 0; // y position
    planets[2].velocity[0] = 0; 
    planets[2].velocity[1] = 13070; // Velocity tangent to the path
}

void calculateGravitationalForces(Planet *planets, double *fx, double *fy) {
    for (int i = 0; i < NUM_PLANETS; ++i) {
        fx[i] = 0;
        fy[i] = 0;
        for (int j = 0; j < NUM_PLANETS; ++j) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double distance_squared = dx * dx + dy * dy;
                double force = (G * planets[i].mass * planets[j].mass) / distance_squared;
                
                fx[i] += force * (dx / sqrt(distance_squared));
                fy[i] += force * (dy / sqrt(distance_squared));
            }
        }
    }
}

void updatePlanets(Planet *planets, double *fx, double *fy) {
    for (int i = 0; i < NUM_PLANETS; ++i) {
        double ax = fx[i] / planets[i].mass;
        double ay = fy[i] / planets[i].mass;

        planets[i].velocity[0] += ax * TIME_STEP;
        planets[i].velocity[1] += ay * TIME_STEP;

        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
    }
}

void printPlanetStates(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; ++i) {
        printf("Planet %d: Mass = %.2e kg, Position = (%.2e, %.2e), Velocity = (%.2e, %.2e)\n", 
            i, planets[i].mass, 
            planets[i].position[0], planets[i].position[1], 
            planets[i].velocity[0], planets[i].velocity[1]);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    double fx[NUM_PLANETS], fy[NUM_PLANETS];

    initializePlanets(planets);

    for (int t = 0; t < 10; ++t) { // Simulate for 10 seconds
        printPlanetStates(planets);
        calculateGravitationalForces(planets, fx, fy);
        updatePlanets(planets, fx, fy);
        sleep(TIME_STEP);
    }

    return 0;
}