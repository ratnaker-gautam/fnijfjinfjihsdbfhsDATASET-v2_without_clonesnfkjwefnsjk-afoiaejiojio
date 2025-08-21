//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5 // Number of planets
#define SIM_DURATION 500 // Total time for simulation in seconds
#define TIME_STEP 1 // Time step for each simulation tick in seconds

typedef struct {
    char name[20];
    double mass; // in kg
    double position[2]; // x and y coordinates
    double velocity[2]; // x and y velocity
} Planet;

// Function to initialize planets
void initializePlanets(Planet *planets) {
    snprintf(planets[0].name, sizeof(planets[0].name), "Earth");
    planets[0].mass = 5.972e24; // kg
    planets[0].position[0] = 0.0; // x
    planets[0].position[1] = 0.0; // y
    planets[0].velocity[0] = 0.0; // vx
    planets[0].velocity[1] = 0.0; // vy

    snprintf(planets[1].name, sizeof(planets[1].name), "Mars");
    planets[1].mass = 6.4171e23; // kg
    planets[1].position[0] = 227.9e9; // x in meters (average distance from sun)
    planets[1].position[1] = 0.0; // y
    planets[1].velocity[0] = 0.0; // vx
    planets[1].velocity[1] = 24.077e3; // vy in m/s

    snprintf(planets[2].name, sizeof(planets[2].name), "Venus");
    planets[2].mass = 4.8675e24; // kg
    planets[2].position[0] = 108.2e9; // x in meters
    planets[2].position[1] = 0.0; // y
    planets[2].velocity[0] = 0.0; // vx
    planets[2].velocity[1] = 35.02e3; // vy in m/s

    snprintf(planets[3].name, sizeof(planets[3].name), "Jupiter");
    planets[3].mass = 1.898e27; // kg
    planets[3].position[0] = 778.5e9; // x in meters
    planets[3].position[1] = 0.0; // y
    planets[3].velocity[0] = 0.0; // vx
    planets[3].velocity[1] = 13.07e3; // vy in m/s

    snprintf(planets[4].name, sizeof(planets[4].name), "Saturn");
    planets[4].mass = 5.683e26; // kg
    planets[4].position[0] = 1427.0e9; // x in meters
    planets[4].position[1] = 0.0; // y
    planets[4].velocity[0] = 0.0; // vx
    planets[4].velocity[1] = 9.69e3; // vy in m/s
}

// Function to calculate gravitational force
void calculateGravitationalForce(Planet *planets, double *forces) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        forces[2 * i] = 0.0; // Initialize fx
        forces[2 * i + 1] = 0.0; // Initialize fy
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double distanceSquared = dx * dx + dy * dy;
                double forceMagnitude = (G * planets[i].mass * planets[j].mass) / distanceSquared;

                forces[2 * i] += forceMagnitude * (dx / sqrt(distanceSquared));
                forces[2 * i + 1] += forceMagnitude * (dy / sqrt(distanceSquared));
            }
        }
    }
}

// Function to update positions and velocities
void updatePlanets(Planet *planets, double *forces) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update velocities based on forces
        planets[i].velocity[0] += (forces[2 * i] / planets[i].mass) * TIME_STEP;
        planets[i].velocity[1] += (forces[2 * i + 1] / planets[i].mass) * TIME_STEP;

        // Update positions based on velocity
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
    }
}

// Function to display planet positions
void displayPlanets(Planet *planets) {
    printf("Current positions of planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s --> x: %.2e, y: %.2e\n", planets[i].name, planets[i].position[0], planets[i].position[1]);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    double forces[NUM_PLANETS * 2];
    initializePlanets(planets);

    for (int t = 0; t <= SIM_DURATION; t += TIME_STEP) {
        calculateGravitationalForce(planets, forces);
        updatePlanets(planets, forces);
        displayPlanets(planets);
        // Introduce a little delay for better visibility
        struct timespec req = {0, 100000000}; // 0.1 seconds
        nanosleep(&req, NULL);
    }

    return 0;
}