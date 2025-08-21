//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>

#define NUM_PLANETS 3
#define SIMULATION_STEPS 100
#define G 6.674e-11  // Gravitational constant

typedef struct {
    char name[20];
    double mass;          // in kg
    double position[2];   // x, y position in meters
    double velocity[2];   // vx, vy velocity in m/s
} Planet;

void initializePlanets(Planet planets[]) {
    // Define some planets
    strcpy(planets[0].name, "Earth");
    planets[0].mass = 5.972e24;
    planets[0].position[0] = -1.0e11; // x position
    planets[0].position[1] = 0.0;     // y position
    planets[0].velocity[0] = 0.0;     // vx
    planets[0].velocity[1] = 29780.0; // vy

    strcpy(planets[1].name, "Mars");
    planets[1].mass = 6.417e23;
    planets[1].position[0] = -2.0e11; // x position
    planets[1].position[1] = 0.0;     // y position
    planets[1].velocity[0] = 0.0;     // vx
    planets[1].velocity[1] = 24077.0; // vy

    strcpy(planets[2].name, "Venus");
    planets[2].mass = 4.867e24;
    planets[2].position[0] = -1.5e11; // x position
    planets[2].position[1] = 0.0;     // y position
    planets[2].velocity[0] = 0.0;     // vx
    planets[2].velocity[1] = 35000.0; // vy
}

void computeGravitationalForce(Planet *p1, Planet *p2, double *force) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double distance_squared = dx * dx + dy * dy;
    double distance = sqrt(distance_squared);
    
    if (distance == 0) return;

    double f = G * (p1->mass * p2->mass) / distance_squared;
    force[0] = f * (dx / distance); // fx
    force[1] = f * (dy / distance); // fy
}

void updatePlanet(Planet *planet, double dt) {
    planet->position[0] += planet->velocity[0] * dt;
    planet->position[1] += planet->velocity[1] * dt;
}

void printSimulationState(Planet planets[]) {
    printf("\nCurrent Planet States:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Position (%.2e, %.2e) Velocity (%.2e, %.2e)\n", 
            planets[i].name, planets[i].position[0], 
            planets[i].position[1], planets[i].velocity[0], 
            planets[i].velocity[1]);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    printf("=== Welcome to the Planet Gravity Simulation ===\n");
    printf("Watch the planets dance in the cosmic ballet!\n\n");

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        double forces[NUM_PLANETS][2] = {0};
        
        // Calculate forces between each pair of planets
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    double f[2];
                    computeGravitationalForce(&planets[i], &planets[j], f);
                    forces[i][0] += f[0];
                    forces[i][1] += f[1];
                }
            }
        }

        // Update velocities and positions based on the computed forces
        for (int i = 0; i < NUM_PLANETS; i++) {
            planets[i].velocity[0] += (forces[i][0] / planets[i].mass) * 1.0; // dt = 1 for simplicity
            planets[i].velocity[1] += (forces[i][1] / planets[i].mass) * 1.0;

            updatePlanet(&planets[i], 1.0); // Update for dt = 1 second
        }

        printSimulationState(planets);
        
        // Simulation speed control
        usleep(500000); // Sleep for half a second
    }

    printf("\n=== Simulation Finished ===\n");
    return 0;
}