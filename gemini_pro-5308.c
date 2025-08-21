//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define DT 1000 // Time step (seconds)
#define NUM_PLANETS 10 // Number of planets

typedef struct {
    double mass; // Mass (kilograms)
    double x; // X-coordinate (meters)
    double y; // Y-coordinate (meters)
    double vx; // X-velocity (meters per second)
    double vy; // Y-velocity (meters per second)
} Planet;

Planet planets[NUM_PLANETS];

void initializePlanets() {
    // Set the initial conditions for the planets
    planets[0].mass = 1e24; // Earth
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;
    
    planets[1].mass = 1e23; // Mars
    planets[1].x = 2e11;
    planets[1].y = 0;
    planets[1].vx = 0;
    planets[1].vy = 2000;
    
    planets[2].mass = 1e22; // Venus
    planets[2].x = -2e11;
    planets[2].y = 0;
    planets[2].vx = 0;
    planets[2].vy = -2000;
    
    planets[3].mass = 1e21; // Mercury
    planets[3].x = 0;
    planets[3].y = 4e10;
    planets[3].vx = 4000;
    planets[3].vy = 0;
    
    planets[4].mass = 1e20; // Jupiter
    planets[4].x = 0;
    planets[4].y = -4e10;
    planets[4].vx = -4000;
    planets[4].vy = 0;
    
    planets[5].mass = 1e19; // Saturn
    planets[5].x = 6e10;
    planets[5].y = 0;
    planets[5].vx = 0;
    planets[5].vy = 3000;
    
    planets[6].mass = 1e18; // Uranus
    planets[6].x = -6e10;
    planets[6].y = 0;
    planets[6].vx = 0;
    planets[6].vy = -3000;
    
    planets[7].mass = 1e17; // Neptune
    planets[7].x = 0;
    planets[7].y = 8e10;
    planets[7].vx = 5000;
    planets[7].vy = 0;
    
    planets[8].mass = 1e16; // Pluto
    planets[8].x = 0;
    planets[8].y = -8e10;
    planets[8].vx = -5000;
    planets[8].vy = 0;
    
    planets[9].mass = 1e15; // Eris
    planets[9].x = 1e11;
    planets[9].y = 1e11;
    planets[9].vx = 1000;
    planets[9].vy = 1000;
}

void calculateForces() {
    // Calculate the gravitational forces between all pairs of planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            // Calculate the distance between the planets
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double r = sqrt(dx * dx + dy * dy);
            
            // Calculate the gravitational force between the planets
            double f = G * planets[i].mass * planets[j].mass / (r * r);
            
            // Calculate the direction of the force
            double theta = atan2(dy, dx);
            
            // Apply the force to the planets
            planets[i].vx += f * cos(theta) / planets[i].mass * DT;
            planets[i].vy += f * sin(theta) / planets[i].mass * DT;
            planets[j].vx += f * cos(theta) / planets[j].mass * DT;
            planets[j].vy += f * sin(theta) / planets[j].mass * DT;
        }
    }
}

void updatePositions() {
    // Update the positions of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
    }
}

void printPlanets() {
    // Print the positions of the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%f, %f)\n", i, planets[i].x, planets[i].y);
    }
}

int main() {
    // Initialize the planets
    initializePlanets();
    
    // Simulate the planet motion
    for (int i = 0; i < 10000; i++) {
        calculateForces();
        updatePositions();
    }
    
    // Print the final positions of the planets
    printPlanets();
    
    return 0;
}