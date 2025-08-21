//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 0.000000000066743  // Gravitational constant
#define NUM_PLANETS 3       // Number of planets in simulation
#define TIME_STEP 0.01      // Time step for simulation
#define SIMULATION_TIME 10  // Total simulation time

typedef struct {
    char name[20];
    double mass; // in kg
    double x;    // position x
    double y;    // position y
    double vx;   // velocity x
    double vy;   // velocity y
} Planet;

void initializePlanets(Planet planets[]) {
    // Initializing planets with hypothetical values
    snprintf(planets[0].name, sizeof(planets[0].name), "PlanetA");
    planets[0].mass = 5.974e24; // Earth's mass
    planets[0].x = 0.0;
    planets[0].y = 0.0;
    planets[0].vx = 0.0;
    planets[0].vy = 0.0;

    snprintf(planets[1].name, sizeof(planets[1].name), "PlanetB");
    planets[1].mass = 6.419e23; // Mars' mass
    planets[1].x = 227.9e9;     // distance from Sun in meters
    planets[1].y = 0.0;
    planets[1].vx = 0.0;
    planets[1].vy = 24100;      // orbital speed in m/s

    snprintf(planets[2].name, sizeof(planets[2].name), "PlanetC");
    planets[2].mass = 1.989e30; // Sun's mass
    planets[2].x = 0.0;
    planets[2].y = 0.0;
    planets[2].vx = 0.0;
    planets[2].vy = 0.0;
}

void printPlanetState(Planet p) {
    printf("%s: Position(%.2e, %.2e), Velocity(%.2e, %.2e)\n", 
           p.name, p.x, p.y, p.vx, p.vy);
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * TIME_STEP; // Update position
        planets[i].y += planets[i].vy * TIME_STEP; // Update position
    }
}

void calculateGravitationalForces(Planet planets[]) {
    double fx[NUM_PLANETS] = {0}; // Force components in x direction
    double fy[NUM_PLANETS] = {0}; // Force components in y direction

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) continue;

            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double distance = sqrt(dx * dx + dy * dy);
            double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);

            fx[i] += force * (dx / distance); // Fx component
            fy[i] += force * (dy / distance); // Fy component
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update velocities based on forces
        planets[i].vx += (fx[i] / planets[i].mass) * TIME_STEP;
        planets[i].vy += (fy[i] / planets[i].mass) * TIME_STEP;
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    for (double t = 0; t < SIMULATION_TIME; t += TIME_STEP) {
        system("clear"); // Clear console for better visualization
        printf("Time: %.2f seconds\n", t);
        
        for (int i = 0; i < NUM_PLANETS; i++) {
            printPlanetState(planets[i]);
        }

        calculateGravitationalForces(planets);
        updatePlanetPositions(planets);
        
        usleep(100000); // Sleep for 100ms to visualize the output
    }

    return 0;
}