//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PLANETS 5
#define G 6.67430e-11 // Gravitational constant in m^3 kg^-1 s^-2

typedef struct {
    char name[20];
    double mass; // in kilograms
    double x;    // x position in meters
    double y;    // y position in meters
    double vx;   // x velocity in m/s
    double vy;   // y velocity in m/s
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planets with some arbitrary values
    strcpy(planets[0].name, "Earth");
    planets[0].mass = 5.972e24;
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;

    strcpy(planets[1].name, "Mars");
    planets[1].mass = 6.417e23;
    planets[1].x = 2e11; // 200 million km away
    planets[1].y = 0;
    planets[1].vx = 0;
    planets[1].vy = 24000; // some arbitrary speed

    strcpy(planets[2].name, "Venus");
    planets[2].mass = 4.867e24;
    planets[2].x = 1e11; 
    planets[2].y = 0;
    planets[2].vx = 0;
    planets[2].vy = 35000; 

    strcpy(planets[3].name, "Jupiter");
    planets[3].mass = 1.898e27;
    planets[3].x = 7.785e11; // 778 million km away
    planets[3].y = 0;
    planets[3].vx = 0;
    planets[3].vy = 13000; 

    strcpy(planets[4].name, "Saturn");
    planets[4].mass = 5.683e26;
    planets[4].x = 1.429e12; // 1429 million km
    planets[4].y = 0;
    planets[4].vx = 0;
    planets[4].vy = 9700; 
}

void updatePlanetPositions(Planet planets[], double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

void calculateGravitationalForces(Planet planets[], double forces[][2]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        forces[i][0] = 0; // x-component of force
        forces[i][1] = 0; // y-component of force

        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double forceMagnitude = (G * planets[i].mass * planets[j].mass) / (distance * distance);

                forces[i][0] += forceMagnitude * (dx / distance);
                forces[i][1] += forceMagnitude * (dy / distance);
            }
        }
    }
}

void updatePlanetVelocities(Planet planets[], double forces[][2], double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double ax = forces[i][0] / planets[i].mass;
        double ay = forces[i][1] / planets[i].mass;

        planets[i].vx += ax * dt;
        planets[i].vy += ay * dt;
    }
}

void printPlanetStates(Planet planets[]) {
    printf("Planet States:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s - Position: (%.2e, %.2e) m, Velocity: (%.2e, %.2e) m/s\n",
               planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    double dt = 1e3; // Time step in seconds
    int steps = 100; // Number of steps to simulate

    for (int step = 0; step < steps; step++) {
        double forces[NUM_PLANETS][2]; // 2D arrays to hold forces

        calculateGravitationalForces(planets, forces);
        updatePlanetVelocities(planets, forces, dt);
        updatePlanetPositions(planets, dt);
        printPlanetStates(planets);
    }

    return 0;
}