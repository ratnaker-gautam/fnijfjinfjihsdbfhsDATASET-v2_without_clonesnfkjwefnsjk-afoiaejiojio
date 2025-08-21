//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // gravitational constant
#define NUM_PLANETS 5 // number of planets to simulate
#define TIME_STEP 0.1 // time step for simulation
#define SIMULATION_TIME 100 // total time for simulation

typedef struct {
    char name[20];
    double mass; // in kg
    double position[3]; // in meters [x, y, z]
    double velocity[3]; // in meters/second [vx, vy, vz]
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize the planets with random positions and velocities
    const char* names[NUM_PLANETS] = { "Earth", "Mars", "Jupiter", "Venus", "Saturn" };
    double masses[NUM_PLANETS] = { 5.972e24, 0.64171e24, 1898.19e24, 4.8675e24, 568.34e24 };

    for (int i = 0; i < NUM_PLANETS; i++) {
        strcpy(planets[i].name, names[i]);
        planets[i].mass = masses[i];
        planets[i].position[0] = (rand() % 1000) - 500; // Random x position between -500 and 500
        planets[i].position[1] = (rand() % 1000) - 500; // Random y position between -500 and 500
        planets[i].position[2] = (rand() % 1000) - 500; // Random z position between -500 and 500
        planets[i].velocity[0] = (rand() % 100) / 10.0 - 5; // Random velocity between -5 and 5
        planets[i].velocity[1] = (rand() % 100) / 10.0 - 5;
        planets[i].velocity[2] = (rand() % 100) / 10.0 - 5;
    }
}

void calculateGravitationalForces(Planet planets[], double forces[][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        forces[i][0] = forces[i][1] = forces[i][2] = 0.0; // Reset forces
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double dz = planets[j].position[2] - planets[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                if (distance > 0) {
                    double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                    forces[i][0] += (force * dx) / distance;
                    forces[i][1] += (force * dy) / distance;
                    forces[i][2] += (force * dz) / distance;
                }
            }
        }
    }
}

void updatePlanetPositions(Planet planets[], double forces[][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Calculate acceleration based on force
        double ax = forces[i][0] / planets[i].mass;
        double ay = forces[i][1] / planets[i].mass;
        double az = forces[i][2] / planets[i].mass;

        // Update velocity
        planets[i].velocity[0] += ax * TIME_STEP;
        planets[i].velocity[1] += ay * TIME_STEP;
        planets[i].velocity[2] += az * TIME_STEP;

        // Update position
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
        planets[i].position[2] += planets[i].velocity[2] * TIME_STEP;
    }
}

void printPlanetPositions(Planet planets[]) {
    printf("Current Positions of Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%.2f, %.2f, %.2f)\n", planets[i].name, 
               planets[i].position[0], 
               planets[i].position[1], 
               planets[i].position[2]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Planet planets[NUM_PLANETS];
    double forces[NUM_PLANETS][3];

    initializePlanets(planets);

    for (double t = 0; t < SIMULATION_TIME; t += TIME_STEP) {
        calculateGravitationalForces(planets, forces);
        updatePlanetPositions(planets, forces);
        printPlanetPositions(planets);
    }

    return 0;
}