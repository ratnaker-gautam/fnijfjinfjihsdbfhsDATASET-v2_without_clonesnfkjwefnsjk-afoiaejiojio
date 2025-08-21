//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define DT 0.01 // Time increment (seconds)
#define NUM_BODIES 5  // Number of celestial bodies
#define SIM_TIME 10.0 // Simulation time (seconds)

// Structure representing a celestial body
typedef struct {
    double mass; // Mass of the body (kg)
    double radius; // Radius of the body (m)
    double pos[2]; // Position in 2D space (x, y)
    double vel[2]; // Velocity in 2D space (vx, vy)
} Body;

// Function to print the state of the bodies
void printBodies(Body bodies[], int count, double time) {
    printf("Time: %.2f s\n", time);
    for (int i = 0; i < count; i++) {
        printf("Body %d: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n",
               i, bodies[i].pos[0], bodies[i].pos[1], bodies[i].vel[0], bodies[i].vel[1]);
    }
    printf("----------------------------\n");
}

// Function to update the position and velocity of the bodies
void updateBodies(Body bodies[], int count, double dt) {
    for (int i = 0; i < count; i++) {
        // Simplistic approach for demonstration: apply gravity towards origin
        double distance = sqrt(bodies[i].pos[0] * bodies[i].pos[0] + bodies[i].pos[1] * bodies[i].pos[1]);
        double gravitationalForce = G * bodies[i].mass / (distance * distance); // f = G*m/r^2
        
        // Calculate unit vector towards origin
        double direction[2] = { -bodies[i].pos[0] / distance, -bodies[i].pos[1] / distance };

        // Update velocity based on gravitational force
        bodies[i].vel[0] += direction[0] * gravitationalForce * dt;
        bodies[i].vel[1] += direction[1] * gravitationalForce * dt;

        // Update position based on velocity
        bodies[i].pos[0] += bodies[i].vel[0] * dt;
        bodies[i].pos[1] += bodies[i].vel[1] * dt;
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    Body bodies[NUM_BODIES];

    // Initialize bodies with random parameters
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = rand() % 100 + 1; // Mass between 1 and 100 kg
        bodies[i].radius = rand() % 10 + 1; // Radius between 1 and 10 m
        bodies[i].pos[0] = (rand() % 200 - 100) / 10.0; // Random position x (-10 to 10)
        bodies[i].pos[1] = (rand() % 200 - 100) / 10.0; // Random position y (-10 to 10)
        bodies[i].vel[0] = (rand() % 200 - 100) / 100.0; // Random velocity x (-2 to 2)
        bodies[i].vel[1] = (rand() % 200 - 100) / 100.0; // Random velocity y (-2 to 2)
    }

    double time = 0.0;
    while (time <= SIM_TIME) {
        printBodies(bodies, NUM_BODIES, time);
        updateBodies(bodies, NUM_BODIES, DT);
        time += DT;
    }

    return 0;
}