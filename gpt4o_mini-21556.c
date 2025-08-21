//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time increment for simulation
#define NUM_PLANETS 3  // Number of planets to simulate

typedef struct {
    char name[20];
    double mass; // in kg
    double position[3]; // x, y, z coordinates
    double velocity[3]; // x, y, z velocity
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planets with random properties
    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet_%d", i + 1);
        planets[i].mass = (rand() % 1000 + 1) * 1e24; // mass ranges from 1e24 to 1e27 kg
        for (int j = 0; j < 3; j++) {
            planets[i].position[j] = (rand() % 2001 - 1000); // position ranges from -1000 to 1000
            planets[i].velocity[j] = ((rand() % 201) - 100) * 1e3; // velocity ranges from -100 to 100 km/s
        }
    }
}

void calculateGravitationalForce(Planet *p1, Planet *p2, double *force) {
    double r[3];
    double distanceSquared = 0.0;

    for (int i = 0; i < 3; i++) {
        r[i] = p2->position[i] - p1->position[i];
        distanceSquared += r[i] * r[i];
    }

    if (distanceSquared == 0) return; // No force if planets are at the same position

    double distance = sqrt(distanceSquared);
    double f = (G * p1->mass * p2->mass) / distanceSquared;

    for (int i = 0; i < 3; i++) {
        force[i] = f * (r[i] / distance); // Force components
    }
}

void updatePositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < 3; j++) {
            planets[i].position[j] += planets[i].velocity[j] * TIME_STEP;
        }
    }
}

void updateVelocities(Planet planets[]) {
    double force[NUM_PLANETS][3] = {0};
    double acceleration[3];

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double tempForce[3];
                calculateGravitationalForce(&planets[i], &planets[j], tempForce);
                for (int k = 0; k < 3; k++) {
                    force[i][k] += tempForce[k]; // Summing forces acting on planet i
                }
            }
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < 3; j++) {
            acceleration[j] = force[i][j] / planets[i].mass; // F = m*a -> a = F/m
            planets[i].velocity[j] += acceleration[j] * TIME_STEP; // update velocity
        }
    }
}

void printPlanetState(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s - Position: (%.2f, %.2f, %.2f) | Velocity: (%.2f, %.2f, %.2f)\n",
            planets[i].name,
            planets[i].position[0], planets[i].position[1], planets[i].position[2],
            planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    printf("Initial State of Planets:\n");
    printPlanetState(planets);
    printf("\nSimulating Gravity...\n");

    for (int t = 0; t < 100; t++) { // Simulate for 100 time steps
        updateVelocities(planets);
        updatePositions(planets);
        printf("\nTime: %.2f seconds\n", t * TIME_STEP);
        printPlanetState(planets);
        usleep(100000); // Sleep for 0.1 second for better visualization
    }

    return 0;
}