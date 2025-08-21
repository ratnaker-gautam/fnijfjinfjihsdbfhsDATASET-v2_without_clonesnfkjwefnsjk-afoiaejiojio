//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11
#define NUM_PLANETS 5
#define TIME_STEP 3600
#define SIMULATION_TIME 86400
#define PI 3.14159265358979323846

typedef struct {
    char name[50];
    double mass;     // in kilograms
    double radius;   // in meters
    double x;        // x position in meters
    double y;        // y position in meters
    double vx;       // velocity in x direction in m/s
    double vy;       // velocity in y direction in m/s
} Planet;

void initializePlanets(Planet planets[]);
void updatePositions(Planet planets[]);
void calculateForces(Planet planets[]);
void printPlanetStates(const Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    for (double t = 0; t < SIMULATION_TIME; t += TIME_STEP) {
        calculateForces(planets);
        updatePositions(planets);
        printPlanetStates(planets);
        printf("Simulation Time: %f hours\n", t / 3600);
        printf("--------------------------------------------------\n");
        sleep(1);
    }

    return 0;
}

void initializePlanets(Planet planets[]) {
    // Initialize planet properties
    strcpy(planets[0].name, "Earth");
    planets[0].mass = 5.972e24;
    planets[0].radius = 6.371e6;
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;

    strcpy(planets[1].name, "Mars");
    planets[1].mass = 6.417e23;
    planets[1].radius = 3.389e6;
    planets[1].x = 227.9e9; // Mars's semi-major axis in meters
    planets[1].y = 0;
    planets[1].vx = 0;
    planets[1].vy = 24.077; // Orbital speed in m/s

    strcpy(planets[2].name, "Jupiter");
    planets[2].mass = 1.898e27;
    planets[2].radius = 7.1492e7;
    planets[2].x = 778.5e9; // Jupiter's semi-major axis
    planets[2].y = 0;
    planets[2].vx = 0;
    planets[2].vy = 13.07;

    strcpy(planets[3].name, "Venus");
    planets[3].mass = 4.867e24;
    planets[3].radius = 6.0518e6;
    planets[3].x = 108.2e9; // Venus's semi-major axis
    planets[3].y = 0;
    planets[3].vx = 0;
    planets[3].vy = 35.02;

    strcpy(planets[4].name, "Saturn");
    planets[4].mass = 5.683e26;
    planets[4].radius = 6.0268e7;
    planets[4].x = 1.429e12; // Saturn's semi-major axis
    planets[4].y = 0;
    planets[4].vx = 0;
    planets[4].vy = 9.69;
}

void calculateForces(Planet planets[]) {
    double fx[NUM_PLANETS] = {0};
    double fy[NUM_PLANETS] = {0};

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);

                fx[i] += force * (dx / distance);
                fy[i] += force * (dy / distance);
            }
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update velocities based on forces
        planets[i].vx += (fx[i] / planets[i].mass) * TIME_STEP;
        planets[i].vy += (fy[i] / planets[i].mass) * TIME_STEP;
    }
}

void updatePositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update positions based on velocities
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

void printPlanetStates(const Planet planets[]) {
    printf("Planet States:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Name: %s, Mass: %.3e kg, Position: (%.3e, %.3e) m, Velocity: (%.3e, %.3e) m/s\n", 
                planets[i].name, planets[i].mass, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}