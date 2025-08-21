//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // for sleep function

#define G 6.67430e-11   // Gravitational constant
#define TIMESTEP 86400  // One day in seconds
#define NUM_BODIES 9    // Number of bodies in the solar system

typedef struct {
    char name[20];
    double mass;        // in kg
    double radius;      // in meters
    double pos[3];      // x, y, z coordinates
    double vel[3];      // velocity in x, y, z
} CelestialBody;

CelestialBody bodies[NUM_BODIES];

void initializeSolarSystem() {
    // Initialize the Solar System bodies
    // Masses: Sun, Mercury, Venus, Earth, Mars, Jupiter, Saturn, Uranus, Neptune
    double masses[NUM_BODIES] = {
        1.989e30, 3.285e23, 4.867e24, 5.972e24, 6.417e23,
        1.898e27, 5.683e26, 8.681e25, 1.024e26
    };

    // Radii: in meters (approximate) 
    double radii[NUM_BODIES] = {
        6.9634e8, 2.4397e6, 6.0518e6, 6.371e6, 3.3895e6, 
        6.9911e7, 5.8232e7, 2.5362e7, 2.4622e7
    };

    // Initial positions (simplified, circular orbits with varying radii)
    double initial_positions[NUM_BODIES][3] = {
        {0.0, 0.0, 0.0},                // Sun at origin
        {5.790e10, 0.0, 0.0},           // Mercury
        {1.082e11, 0.0, 0.0},           // Venus
        {1.496e11, 0.0, 0.0},           // Earth
        {2.279e11, 0.0, 0.0},           // Mars
        {7.785e11, 0.0, 0.0},           // Jupiter
        {1.427e12, 0.0, 0.0},           // Saturn
        {2.871e12, 0.0, 0.0},           // Uranus
        {4.495e12, 0.0, 0.0}            // Neptune
    };

    // Initialize celestial bodies
    for(int i = 0; i < NUM_BODIES; i++) {
        snprintf(bodies[i].name, sizeof(bodies[i].name), "Body %d", i + 1);
        bodies[i].mass = masses[i];
        bodies[i].radius = radii[i];
        for (int j = 0; j < 3; j++) {
            bodies[i].pos[j] = initial_positions[i][j];
            bodies[i].vel[j] = 0.0; // Initial velocity is 0 for simulation simplification
        }
    }
}

void updateVelocities() {
    double force[3];
    double distance_squared;

    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                // Calculate distance squared
                distance_squared = pow(bodies[j].pos[0] - bodies[i].pos[0], 2) +
                                   pow(bodies[j].pos[1] - bodies[i].pos[1], 2) +
                                   pow(bodies[j].pos[2] - bodies[i].pos[2], 2);
                
                // Gravitational force calculation
                double force_magnitude = G * (bodies[i].mass * bodies[j].mass) / distance_squared;
                for (int k = 0; k < 3; k++) {
                    force[k] = force_magnitude * (bodies[j].pos[k] - bodies[i].pos[k]) / sqrt(distance_squared);
                    bodies[i].vel[k] += force[k] / bodies[i].mass * TIMESTEP;
                }
            }
        }
    }
}

void updatePositions() {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < 3; j++) {
            bodies[i].pos[j] += bodies[i].vel[j] * TIMESTEP;
        }
    }
}

void printPositions() {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("%s Position: (%.2e, %.2e, %.2e)\n",
                bodies[i].name,
                bodies[i].pos[0],
                bodies[i].pos[1],
                bodies[i].pos[2]);
    }
    printf("\n");
}

int main() {
    initializeSolarSystem();

    for (int t = 0; t < 365; t++) { // Simulate for one year
        printf("Day %d:\n", t + 1);
        updateVelocities();
        updatePositions();
        printPositions();
        sleep(1); // Slow down the output for readability
    }

    return 0;
}