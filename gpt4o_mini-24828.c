//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define G 6.67430e-11   // Gravitational constant
#define MAX_BODIES 100  // Maximum number of celestial bodies
#define TIME_STEP 1.0   // Time step for simulation (in seconds)

typedef struct {
    char name[20];
    double mass;      // Mass in kg
    double radius;    // Radius in meters
    double position[3]; // Position in meters (x, y, z)
    double velocity[3]; // Velocity in m/s (vx, vy, vz)
} Body;

Body bodies[MAX_BODIES];
int bodyCount = 0;

// Function to compute the gravitational force between two bodies
void computeGravity(Body *a, Body *b, double *force) {
    double dx = b->position[0] - a->position[0];
    double dy = b->position[1] - a->position[1];
    double dz = b->position[2] - a->position[2];
    
    double distanceSquared = dx*dx + dy*dy + dz*dz;
    double distance = sqrt(distanceSquared);

    if (distance < (a->radius + b->radius)) {
        // Avoid division by zero and overlapping bodies
        force[0] = force[1] = force[2] = 0.0;
        return;
    }

    double forceMagnitude = (G * a->mass * b->mass) / distanceSquared;

    force[0] = forceMagnitude * (dx / distance);
    force[1] = forceMagnitude * (dy / distance);
    force[2] = forceMagnitude * (dz / distance);
}

// Function to update the position and velocity of a body
void updateBody(Body *body, double *netForce) {
    // Calculate acceleration
    double ax = netForce[0] / body->mass;
    double ay = netForce[1] / body->mass;
    double az = netForce[2] / body->mass;

    // Update velocity
    body->velocity[0] += ax * TIME_STEP;
    body->velocity[1] += ay * TIME_STEP;
    body->velocity[2] += az * TIME_STEP;

    // Update position
    body->position[0] += body->velocity[0] * TIME_STEP;
    body->position[1] += body->velocity[1] * TIME_STEP;
    body->position[2] += body->velocity[2] * TIME_STEP;
}

// Function to populate sample bodies
void initializeBodies() {
    strcpy(bodies[0].name, "Earth");
    bodies[0].mass = 5.972e24; // kg
    bodies[0].radius = 6371000; // meters
    bodies[0].position[0] = 0; 
    bodies[0].position[1] = 0; 
    bodies[0].position[2] = 0; 
    bodies[0].velocity[0] = 0; 
    bodies[0].velocity[1] = 0; 
    bodies[0].velocity[2] = 0; 

    strcpy(bodies[1].name, "Moon");
    bodies[1].mass = 7.34767309e22; // kg
    bodies[1].radius = 1737100; // meters
    bodies[1].position[0] = 384400000; 
    bodies[1].position[1] = 0; 
    bodies[1].position[2] = 0; 
    bodies[1].velocity[0] = 0; 
    bodies[1].velocity[1] = 1022; // m/s
    bodies[1].velocity[2] = 0; 

    bodyCount = 2; // Total number of initialized bodies
}

// Function to run the simulation
void runSimulation(int steps) {
    for (int step = 0; step < steps; step++) {
        for (int i = 0; i < bodyCount; i++) {
            double netForce[3] = {0.0, 0.0, 0.0};

            for (int j = 0; j < bodyCount; j++) {
                if (i != j) {
                    double force[3];
                    computeGravity(&bodies[i], &bodies[j], force);
                    netForce[0] += force[0];
                    netForce[1] += force[1];
                    netForce[2] += force[2];
                }
            }

            updateBody(&bodies[i], netForce);
        }

        // Output positions for this step
        printf("Time: %ds\n", (step + 1) * TIME_STEP);
        for (int i = 0; i < bodyCount; i++) {
            printf("%s Position: (%.2f, %.2f, %.2f) m\n", bodies[i].name, 
                    bodies[i].position[0], bodies[i].position[1], bodies[i].position[2]);
        }
        printf("\n");
    }
}

int main() {
    initializeBodies();
    int steps = 10; // Define number of simulation steps to run
    runSimulation(steps);
    return 0;
}