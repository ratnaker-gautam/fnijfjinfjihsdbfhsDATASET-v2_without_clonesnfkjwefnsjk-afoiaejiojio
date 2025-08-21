//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: interoperable
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY_CONSTANT 6.67430e-11  // m^3 kg^-1 s^-2
#define EARTH_MASS 5.972e24           // kg
#define MOON_MASS 7.34767309e22       // kg
#define SIMULATION_DURATION 60         // in seconds
#define TIMESTEP 0.1                   // in seconds

typedef struct {
    double x, y;  // position
    double vx, vy;  // velocity
    double mass;  // mass
} Body;

void initializeBodies(Body* earth, Body* moon) {
    // Initialize Earth
    earth->x = 0.0;
    earth->y = 0.0;
    earth->vx = 0.0;
    earth->vy = 0.0;
    earth->mass = EARTH_MASS;

    // Initialize Moon at distance of 384400000 meters from Earth
    moon->x = 384400000.0;
    moon->y = 0.0;
    moon->vx = 0.0;
    moon->vy = 1022.0; // Approx orbital velocity
    moon->mass = MOON_MASS;
}

void computeForces(Body* earth, Body* moon, double* fx, double* fy) {
    double dx = moon->x - earth->x;
    double dy = moon->y - earth->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Prevent division by zero
    
    double force = (GRAVITY_CONSTANT * earth->mass * moon->mass) / (distance * distance);
    
    *fx = force * (dx / distance);
    *fy = force * (dy / distance);
}

void updateBodies(Body* earth, Body* moon, double fx, double fy, double dt) {
    // Update moon's velocity and position
    moon->vx += fx / moon->mass * dt;
    moon->vy += fy / moon->mass * dt;
    
    moon->x += moon->vx * dt;
    moon->y += moon->vy * dt;
}

void printPositions(double time, Body* earth, Body* moon) {
    printf("Time: %.2f s\n", time);
    printf("Earth Position: (%.2f, %.2f)\n", earth->x, earth->y);
    printf("Moon Position: (%.2f, %.2f)\n", moon->x, moon->y);
    printf("-------------------------\n");
}

int main() {
    Body earth, moon;
    double fx, fy;

    initializeBodies(&earth, &moon);

    // Simulation loop
    for (double t = 0; t <= SIMULATION_DURATION; t += TIMESTEP) {
        computeForces(&earth, &moon, &fx, &fy);
        updateBodies(&earth, &moon, fx, fy, TIMESTEP);
        printPositions(t, &earth, &moon);
    }

    return 0;
}