//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5
#define TIME_STEP 1 // seconds
#define MAX_VELOCITY 10.0 // Maximum velocity for planets

typedef struct {
    double mass; // in kg
    double position[2]; // x, y coordinates
    double velocity[2]; // vx, vy velocities
} Planet;

void initializePlanets(Planet planets[]) {
    planets[0] = (Planet) {1.989e30, {0.0, 0.0}, {0.0, 0.0}}; // Sun
    planets[1] = (Planet) {5.972e24, {1.496e11, 0.0}, {0.0, 29780.0}}; // Earth
    planets[2] = (Planet) {7.34767309e22, {1.496e11 + 3.844e8, 0.0}, {0.0, 29780.0 + 1020.0}}; // Moon
    planets[3] = (Planet) {6.4171e23, {2.279e11, 0.0}, {0.0, 24077.0}}; // Mars
    planets[4] = (Planet) {1.898e27, {7.785e11, 0.0}, {0.0, 13070.0}}; // Jupiter
}

void calculateGravitationalForces(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double dist = sqrt(dx * dx + dy * dy);
                double force = (G * planets[i].mass * planets[j].mass) / (dist * dist);

                planets[i].velocity[0] += (force * dx / dist / planets[i].mass) * TIME_STEP;
                planets[i].velocity[1] += (force * dy / dist / planets[i].mass) * TIME_STEP;
            }
        }
    }
}

void updatePositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;

        // Limit velocities to MAX_VELOCITY
        double speed = sqrt(planets[i].velocity[0] * planets[i].velocity[0] + 
                            planets[i].velocity[1] * planets[i].velocity[1]);
        if (speed > MAX_VELOCITY) {
            planets[i].velocity[0] *= MAX_VELOCITY / speed;
            planets[i].velocity[1] *= MAX_VELOCITY / speed;
        }
    }
}

void printPlanetPositions(Planet planets[]) {
    printf("\033[H\033[J"); // Clear screen
    printf("Current Positions of Celestial Bodies:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Position (x: %.2e, y: %.2e)\n", i, planets[i].position[0], planets[i].position[1]);
    }
    printf("\n");
}

void runSimulation() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        calculateGravitationalForces(planets);
        updatePositions(planets);
        printPlanetPositions(planets);
        sleep(1); // Sleep for 1 second between updates
    }
}

int main() {
    printf("Initializing Cyberpunk Planet Gravity Simulation...\n");
    runSimulation();
    return 0;
}