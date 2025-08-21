//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational Constant

// Define the planet structure
typedef struct Planet {
    double x, y, z; // Position
    double vx, vy, vz; // Velocity
    double m; // Mass
} Planet;

// Define the simulation settings
#define PLANETS 8 // Number of planets
#define TIMESTEP 0.01 // Time step for integration
#define SIMULATION_TIME 1000.0 // Simulation time in seconds

// Initialize the planets
void initPlanets(Planet planets[]) {
    // Set random positions and velocities for each planet
    for (int i = 0; i < PLANETS; i++) {
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;
        planets[i].vx = rand() % 10 - 5;
        planets[i].vy = rand() % 10 - 5;
        planets[i].vz = rand() % 10 - 5;
        planets[i].m = rand() % 1000;
    }
}

// Calculate the force between two planets
void calculateForces(Planet planets[], int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        for (int j = i + 1; j < numPlanets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double dz = planets[j].z - planets[i].z;
            double r = sqrt(dx*dx + dy*dy + dz*dz);
            double f = G * planets[i].m * planets[j].m / pow(r, 2);
            planets[i].vx -= dx * f;
            planets[i].vy -= dy * f;
            planets[i].vz -= dz * f;
            planets[j].vx += dx * f;
            planets[j].vy += dy * f;
            planets[j].vz += dz * f;
        }
    }
}

// Update the positions and velocities of the planets
void updatePlanets(Planet planets[], int numPlanets, double dt) {
    for (int i = 0; i < numPlanets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
        planets[i].z += planets[i].vz * dt;
    }
}

// Print the current state of the simulation
void printPlanets(Planet planets[], int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    Planet planets[PLANETS];
    initPlanets(planets);

    double dt = TIMESTEP;
    int steps = (int) (SIMULATION_TIME / dt);

    for (int i = 0; i < steps; i++) {
        calculateForces(planets, PLANETS);
        updatePlanets(planets, PLANETS, dt);
        printPlanets(planets, PLANETS);
    }

    return 0;
}