//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: multivariable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265358979323846
#define NUM_PLANETS 5
#define TIME_STEP 3600 // One hour in seconds
#define SIM_DAYS 30 // Total simulation time in days

typedef struct {
    char name[20];
    double mass; // in kilograms
    double position[3]; // x, y, z coordinates
    double velocity[3]; // velocity in x, y, z directions
} Planet;

void initializePlanets(Planet planets[]) {
    srand(time(NULL));

    // Initialize planets with random positions and velocities
    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet%d", i + 1);
        planets[i].mass = (rand() % 1000 + 100) * 1e24; // Random mass between 100e24 and 1100e24 kg
        planets[i].position[0] = (rand() % 2000 - 1000) * 1e9; // Random x position in meters
        planets[i].position[1] = (rand() % 2000 - 1000) * 1e9; // Random y position in meters
        planets[i].position[2] = (rand() % 2000 - 1000) * 1e9; // Random z position in meters
        planets[i].velocity[0] = (rand() % 1000 - 500) * 1e3; // Random x velocity in m/s
        planets[i].velocity[1] = (rand() % 1000 - 500) * 1e3; // Random y velocity in m/s
        planets[i].velocity[2] = (rand() % 1000 - 500) * 1e3; // Random z velocity in m/s
    }
}

void updatePosition(Planet *planet) {
    for (int i = 0; i < 3; i++) {
        planet->position[i] += planet->velocity[i] * TIME_STEP;
    }
}

void calculateForces(Planet planets[], double forces[][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < 3; j++) {
            forces[i][j] = 0; // Initialize force vector
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double dz = planets[j].position[2] - planets[i].position[2];
                double distance = sqrt(dx*dx + dy*dy + dz*dz);
                
                // Calculate gravitational force
                double forceMagnitude = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                forces[i][0] += forceMagnitude * (dx / distance); // Fx
                forces[i][1] += forceMagnitude * (dy / distance); // Fy
                forces[i][2] += forceMagnitude * (dz / distance); // Fz
            }
        }
    }
}

void updateVelocity(Planet *planet, double forces[]) {
    for (int i = 0; i < 3; i++) {
        double acceleration = forces[i] / planet->mass; // F = ma --> a = F/m
        planet->velocity[i] += acceleration * TIME_STEP; // v = u + at
    }
}

void printPlanetStatus(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Position(%e, %e, %e) Velocity(%e, %e, %e)\n",
               planets[i].name,
               planets[i].position[0],
               planets[i].position[1],
               planets[i].position[2],
               planets[i].velocity[0],
               planets[i].velocity[1],
               planets[i].velocity[2]);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    double forces[NUM_PLANETS][3];

    initializePlanets(planets);

    printf("Initial status of planets:\n");
    printPlanetStatus(planets);

    for (int day = 0; day < SIM_DAYS; day++) {
        printf("\nDay %d:\n", day + 1);
        
        calculateForces(planets, forces);
        
        for (int i = 0; i < NUM_PLANETS; i++) {
            updateVelocity(&planets[i], forces[i]);
            updatePosition(&planets[i]);
        }
        
        printPlanetStatus(planets);
    }

    return 0;
}