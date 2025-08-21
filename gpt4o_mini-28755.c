//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 0.1 // time increment for simulation
#define NUM_BODIES 5 // number of celestial bodies

// Struct to represent a celestial body
typedef struct {
    char name[20];
    double mass; // in kg
    double position[3]; // x, y, z in meters
    double velocity[3]; // vx, vy, vz in m/s
} Body;

// Function to calculate the gravitational force exerted on body1 by body2
void calculateGravitationalForce(Body *body1, Body *body2, double *force) {
    double distance[3];
    for (int i = 0; i < 3; i++) {
        distance[i] = body2->position[i] - body1->position[i];
    }

    double r = sqrt(distance[0] * distance[0] + distance[1] * distance[1] + distance[2] * distance[2]);
    double magnitude = (G * body1->mass * body2->mass) / (r * r);
    
    for (int i = 0; i < 3; i++) {
        force[i] += magnitude * (distance[i] / r); // F = G*(m1*m2)/r^2 * (r/r)
    }
}

// Function to update the position and velocity of the bodies
void updateBodies(Body *bodies, double dt) {
    double forces[NUM_BODIES][3]; // to store the forces on each body

    // Initialize forces
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < 3; j++) {
            forces[i][j] = 0.0;
        }
    }

    // Calculate forces between each pair of bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                calculateGravitationalForce(&bodies[i], &bodies[j], forces[i]);
            }
        }
    }

    // Update the position and velocity of each body
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < 3; j++) {
            // Update velocity: v = u + at
            bodies[i].velocity[j] += (forces[i][j] / bodies[i].mass) * dt;
            // Update position: s = ut + (1/2)at^2
            bodies[i].position[j] += bodies[i].velocity[j] * dt;
        }
    }
}

// Function to print the status of celestial bodies
void printBodies(Body *bodies) {
    printf("\n--- Celestial Bodies Status ---\n");
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Name: %s\n", bodies[i].name);
        printf("Mass: %.2e kg\n", bodies[i].mass);
        printf("Position: (%.2f, %.2f, %.2f) m\n", 
                bodies[i].position[0], bodies[i].position[1], bodies[i].position[2]);
        printf("Velocity: (%.2f, %.2f, %.2f) m/s\n\n", 
                bodies[i].velocity[0], bodies[i].velocity[1], bodies[i].velocity[2]);
    }
}

int main() {
    // Create an array of celestial bodies
    Body bodies[NUM_BODIES] = {
        {"Earth", 5.972e24, {0, 0, 0}, {0, 0, 0}},
        {"Moon", 7.348e22, {384400000, 0, 0}, {0, 1022, 0}},
        {"Sun", 1.989e30, {149600000000, 0, 0}, {0, 0, 0}},
        {"Mars", 6.417e23, {227940000000, 0, 0}, {0, 24000, 0}},
        {"Venus", 4.867e24, {108200000000, 0, 0}, {0, 35000, 0}}
    };

    // Simulate for a certain amount of time
    double totalTime = 3600 * 24; // 1 day
    int steps = (int)(totalTime / TIME_STEP);

    for (int i = 0; i < steps; i++) {
        updateBodies(bodies, TIME_STEP);
        if (i % 100 == 0) { // print every 10 minutes
            printBodies(bodies);
        }
    }

    return 0;
}