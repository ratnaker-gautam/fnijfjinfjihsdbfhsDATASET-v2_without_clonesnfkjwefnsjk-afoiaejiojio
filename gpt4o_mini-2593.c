//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

// Constants
#define G 6.67430e-11  // Gravitational constant
#define TIME_STEP 0.1  // Time step for the simulation
#define NUM_BODIES 3   // Number of celestial bodies

// Struct to represent a celestial body
typedef struct {
    char name[20];
    double mass;      // in kg
    double position[3]; // [x, y, z] in meters
    double velocity[3]; // [vx, vy, vz] in meters/second
} CelestialBody;

// Function to calculate the gravitational force between two bodies
void calculate_gravity(CelestialBody *a, CelestialBody *b, double *force) {
    double r[3];
    double dist;

    // Calculate the distance vector and magnitude
    for (int i = 0; i < 3; i++) {
        r[i] = b->position[i] - a->position[i];
    }
    dist = sqrt(r[0]*r[0] + r[1]*r[1] + r[2]*r[2]);
    
    // Calculate gravitational force
    if (dist > 0) {
        double f = G * (a->mass * b->mass) / (dist * dist);
        for (int i = 0; i < 3; i++) {
            force[i] = (f / dist) * r[i]; // force vector
        }
    } else {
        for (int i = 0; i < 3; i++) {
            force[i] = 0; // No force when distance is zero (though unlikely)
        }
    }
}

// Function to update the position and velocity of a body
void update_body(CelestialBody *body, double forces[3]) {
    for (int i = 0; i < 3; i++) {
        body->velocity[i] += (forces[i] / body->mass) * TIME_STEP;
        body->position[i] += body->velocity[i] * TIME_STEP;
    }
}

// Function to print the state of the simulation
void print_state(CelestialBody bodies[NUM_BODIES]) {
    printf("Current state of celestial bodies:\n");
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("%s: Position = (%.2f, %.2f, %.2f), Velocity = (%.2f, %.2f, %.2f)\n", 
               bodies[i].name, bodies[i].position[0], bodies[i].position[1], 
               bodies[i].position[2], bodies[i].velocity[0], 
               bodies[i].velocity[1], bodies[i].velocity[2]);
    }
    printf("------------------------------------------------\n");
}

int main() {
    // Initialize celestial bodies
    CelestialBody bodies[NUM_BODIES] = {
        {"Earth", 5.972e24, {0, 0, 0}, {0, 0, 0}},
        {"Moon", 7.34767309e22, {384400000, 0, 0}, {0, 1022, 0}},
        {"Mars", 6.4171e23, {227940000000, 0, 0}, {0, 24000, 0}}
    };

    // Simulation loop
    while (1) {
        double forces[3][3] = {0}; // [body1][force vector]

        // Calculate forces
        for (int i = 0; i < NUM_BODIES; i++) {
            for (int j = 0; j < NUM_BODIES; j++) {
                if (i != j) {
                    double force[3];
                    calculate_gravity(&bodies[i], &bodies[j], force);
                    for (int k = 0; k < 3; k++) {
                        forces[i][k] += force[k]; // Accumulate forces for body i
                    }
                }
            }
        }

        // Update bodies
        for (int i = 0; i < NUM_BODIES; i++) {
            update_body(&bodies[i], forces[i]);
        }

        // Print state
        print_state(bodies);
        
        // Sleep for a second to simulate real time
        sleep(1);
    }

    return 0;
}