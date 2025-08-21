//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11  // Gravitational constant
#define TIME_STEP 0.01 // Time step for simulation
#define NUM_PLANETS 3  // Number of planets

typedef struct {
    double mass;    // Mass of the planet
    double position[3]; // Position (x, y, z)
    double velocity[3]; // Velocity (vx, vy, vz)
    double acceleration[3]; // Acceleration (ax, ay, az)
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planets with positions, masses, and velocities
    planets[0].mass = 5.972e24; // Earth
    planets[0].position[0] = 0; 
    planets[0].position[1] = 0; 
    planets[0].position[2] = 0; 
    planets[0].velocity[0] = 0; 
    planets[0].velocity[1] = 0; 
    planets[0].velocity[2] = 0; 

    planets[1].mass = 7.348e22; // Moon
    planets[1].position[0] = 384400e3; // Distance from Earth to Moon
    planets[1].position[1] = 0; 
    planets[1].position[2] = 0; 
    planets[1].velocity[0] = 0; 
    planets[1].velocity[1] = 1022; // Orbital velocity
    planets[1].velocity[2] = 0; 

    planets[2].mass = 1.989e30; // Sun
    planets[2].position[0] = 1.496e11; // Distance from Earth to Sun
    planets[2].position[1] = 0; 
    planets[2].position[2] = 0; 
    planets[2].velocity[0] = 0; 
    planets[2].velocity[1] = 29780; // Orbital velocity
    planets[2].velocity[2] = 0; 
}

void calculateGravitationalForces(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double dz = planets[j].position[2] - planets[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * planets[i].mass * planets[j].mass / (distance * distance);
                planets[i].acceleration[0] += force * dx / (distance * planets[i].mass);
                planets[i].acceleration[1] += force * dy / (distance * planets[i].mass);
                planets[i].acceleration[2] += force * dz / (distance * planets[i].mass);
            }
        }
    }
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < 3; j++) {
            planets[i].velocity[j] += planets[i].acceleration[j] * TIME_STEP;
            planets[i].position[j] += planets[i].velocity[j] * TIME_STEP;
            planets[i].acceleration[j] = 0; // Reset acceleration after update
        }
    }
}

void printPlanetStates(Planet planets[], int step) {
    printf("Step %d:\n", step);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d - Mass: %.2e kg, Position: (%.2e, %.2e, %.2e), Velocity: (%.2e, %.2e, %.2e)\n",
                i+1, planets[i].mass, planets[i].position[0], planets[i].position[1], planets[i].position[2],
                planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    int simulation_steps = 100;
    for (int step = 0; step < simulation_steps; step++) {
        calculateGravitationalForces(planets);
        updatePlanetPositions(planets);
        printPlanetStates(planets, step);
        usleep(100000); // Sleep for 0.1 seconds to simulate real-time
    }
    
    return 0;
}