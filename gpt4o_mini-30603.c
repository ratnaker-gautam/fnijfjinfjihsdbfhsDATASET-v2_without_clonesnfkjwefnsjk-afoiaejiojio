//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define TIMESTEP 0.01 // Time step for the simulation
#define NUM_PLANETS 3  // Number of planets

typedef struct {
    char name[50];
    double mass;   // Mass of the planet (kg)
    double radius; // Radius of the planet (m)
    double position[3]; // Position (x, y, z) in space (meters)
    double velocity[3]; // Velocity (vx, vy, vz) in space (m/s)
} Planet;

void initializePlanets(Planet planets[]);
void calculateForces(Planet planets[], double forces[][3]);
void updatePlanets(Planet planets[], double forces[][3]);
void printPlanetData(Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    double forces[NUM_PLANETS][3] = {0}; // Force arrays for each planet

    for (int step = 0; step < 1000; step++) {
        // Calculate gravitational forces acting on each planet
        calculateForces(planets, forces);

        // Update positions and velocities based on the forces calculated
        updatePlanets(planets, forces);

        // Print current state of the planets
        printf("Step %d:\n", step);
        printPlanetData(planets);

        // Wait for a small amount of time before the next step
        usleep(100000); // 0.1 seconds for better visualization
    }

    return 0;
}

void initializePlanets(Planet planets[]) {
    // Initialize planets with arbitrary positions, masses, and names
    strcpy(planets[0].name, "Earth");
    planets[0].mass = 5.972e24;
    planets[0].radius = 6.371e6;
    planets[0].position[0] = 0;
    planets[0].position[1] = 0;
    planets[0].position[2] = 0;
    planets[0].velocity[0] = 0;
    planets[0].velocity[1] = 0;

    strcpy(planets[1].name, "Mars");
    planets[1].mass = 0.64171e24;
    planets[1].radius = 3.3895e6;
    planets[1].position[0] = 2.279e11; // 227.9 million km
    planets[1].position[1] = 0;
    planets[1].position[2] = 0;
    planets[1].velocity[0] = 0;
    planets[1].velocity[1] = 24.077e3; // km/h to m/s conversion

    strcpy(planets[2].name, "Venus");
    planets[2].mass = 4.8675e24;
    planets[2].radius = 6.0518e6;
    planets[2].position[0] = 1.082e11; // 108.2 million km
    planets[2].position[1] = 0;
    planets[2].position[2] = 0;
    planets[2].velocity[0] = 0;
    planets[2].velocity[1] = 34.784e3; // km/h to m/s conversion
}

void calculateForces(Planet planets[], double forces[][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        forces[i][0] = 0;
        forces[i][1] = 0;
        forces[i][2] = 0;
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double dz = planets[j].position[2] - planets[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double forceMagnitude = (G * planets[i].mass * planets[j].mass) / (distance * distance);

                forces[i][0] += forceMagnitude * (dx / distance);
                forces[i][1] += forceMagnitude * (dy / distance);
                forces[i][2] += forceMagnitude * (dz / distance);
            }
        }
    }
}

void updatePlanets(Planet planets[], double forces[][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update velocity
        planets[i].velocity[0] += (forces[i][0] / planets[i].mass) * TIMESTEP;
        planets[i].velocity[1] += (forces[i][1] / planets[i].mass) * TIMESTEP;
        planets[i].velocity[2] += (forces[i][2] / planets[i].mass) * TIMESTEP;

        // Update position
        planets[i].position[0] += planets[i].velocity[0] * TIMESTEP;
        planets[i].position[1] += planets[i].velocity[1] * TIMESTEP;
        planets[i].position[2] += planets[i].velocity[2] * TIMESTEP;
    }
}

void printPlanetData(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s, Position: (%.2e, %.2e, %.2e), Velocity: (%.2e, %.2e, %.2e)\n",
               planets[i].name,
               planets[i].position[0], planets[i].position[1], planets[i].position[2],
               planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
}