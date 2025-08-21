//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 5
#define SIMULATION_STEPS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float mass; // in kg
    float position[2]; // x, y coordinates
    float velocity[2]; // vx, vy coordinates
    float gravity; // gravitational pull of the planet
} Planet;

void initializePlanet(Planet *planet, const char *name, float mass, float x, float y, float vx, float vy, float gravity) {
    snprintf(planet->name, MAX_NAME_LENGTH, "%s", name);
    planet->mass = mass;
    planet->position[0] = x;
    planet->position[1] = y;
    planet->velocity[0] = vx;
    planet->velocity[1] = vy;
    planet->gravity = gravity;
}

void updatePlanet(Planet *planet, float time_step) {
    // Update velocity based on gravity
    planet->velocity[0] += planet->gravity * time_step; // Gravity affects y axis
    planet->velocity[1] += planet->gravity * time_step; // Gravity affects x axis

    // Update position based on velocity
    planet->position[0] += planet->velocity[0] * time_step;
    planet->position[1] += planet->velocity[1] * time_step;

    // Simulate boundaries to keep the planets in a defined space
    if (planet->position[0] < -50 || planet->position[0] > 50) {
        planet->velocity[0] = -planet->velocity[0]; // Reflect off boundaries
    }
    if (planet->position[1] < -50 || planet->position[1] > 50) {
        planet->velocity[1] = -planet->velocity[1]; // Reflect off boundaries
    }
}

void printPlanetStatus(Planet *planet, int step) {
    printf("Step %d: Planet %s\n", step, planet->name);
    printf(" Position: (%.2f, %.2f)\n", planet->position[0], planet->position[1]);
    printf(" Velocity: (%.2f, %.2f)\n", planet->velocity[0], planet->velocity[1]);
    printf(" Mass: %.2f kg\n", planet->mass);
    printf(" ------------------------------------- \n");
}

int main() {
    Planet planets[NUM_PLANETS];
    
    // Initialize planets with random attributes
    initializePlanet(&planets[0], "Zeroth", 8.0e24, -20, 20, 0, 0, -0.1);
    initializePlanet(&planets[1], "Ateron", 7.0e24, 10, -30, 0, 0, -0.2);
    initializePlanet(&planets[2], "Cadenor", 9.0e24, -30, -10, 0, 0, -0.15);
    initializePlanet(&planets[3], "Lunaris", 6.0e24, 15, 15, 0, 0, -0.05);
    initializePlanet(&planets[4], "Gaiathor", 10.0e24, 0, 0, 0, 0, -0.12);
    
    printf("=== Post-Apocalyptic Planet Gravity Simulation ===\n\n");

    // Start Simulation
    for (int step = 1; step <= SIMULATION_STEPS; step++) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            updatePlanet(&planets[i], 1.0); // Update planets with a time step of 1 second
            printPlanetStatus(&planets[i], step);
        }
        usleep(500000); // Sleep for 0.5 seconds to simulate steady time
    }

    printf("=== Simulation Complete ===\n");

    return 0;
}