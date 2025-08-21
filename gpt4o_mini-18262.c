//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 1 // time step for simulation in seconds
#define MAX_BODIES 100 // maximum number of bodies

typedef struct {
    double mass; // mass of the body (kg)
    double pos[3]; // position of the body in space (x, y, z)
    double vel[3]; // velocity of the body in space (vx, vy, vz)
} Body;

Body bodies[MAX_BODIES]; // array to hold the bodies
int numBodies = 0; // current number of bodies

// Function to add a new celestial body
void addBody(double mass, double x, double y, double z, double vx, double vy, double vz) {
    if (numBodies >= MAX_BODIES) {
        printf("Max number of bodies reached.\n");
        return;
    }
    bodies[numBodies].mass = mass;
    bodies[numBodies].pos[0] = x;
    bodies[numBodies].pos[1] = y;
    bodies[numBodies].pos[2] = z;
    bodies[numBodies].vel[0] = vx;
    bodies[numBodies].vel[1] = vy;
    bodies[numBodies].vel[2] = vz;
    numBodies++;
}

// Function to update the position and velocity of a body
void updateBody(Body* body) {
    body->pos[0] += body->vel[0] * TIME_STEP;
    body->pos[1] += body->vel[1] * TIME_STEP;
    body->pos[2] += body->vel[2] * TIME_STEP;
}

// Function to calculate the gravitational force exerted on body1 by body2
void calculateGravity(Body* body1, Body* body2, double* force) {
    double r[3];
    r[0] = body2->pos[0] - body1->pos[0];
    r[1] = body2->pos[1] - body1->pos[1];
    r[2] = body2->pos[2] - body1->pos[2];

    double distance = sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
    if (distance == 0) return; // Prevent division by zero

    // Calculate gravitational force magnitude
    double forceMagnitude = (G * body1->mass * body2->mass) / (distance * distance);

    // Calculate force components
    force[0] = forceMagnitude * (r[0] / distance);
    force[1] = forceMagnitude * (r[1] / distance);
    force[2] = forceMagnitude * (r[2] / distance);
}

// Function to update the velocities of all bodies based on gravitational forces
void updateVelocities() {
    double force[3];
    for (int i = 0; i < numBodies; i++) {
        double totalForce[3] = {0, 0, 0};
        for (int j = 0; j < numBodies; j++) {
            if (i != j) {
                calculateGravity(&bodies[i], &bodies[j], force);
                totalForce[0] += force[0];
                totalForce[1] += force[1];
                totalForce[2] += force[2];
            }
        }
        // Update velocity based on total force
        bodies[i].vel[0] += (totalForce[0] / bodies[i].mass) * TIME_STEP;
        bodies[i].vel[1] += (totalForce[1] / bodies[i].mass) * TIME_STEP;
        bodies[i].vel[2] += (totalForce[2] / bodies[i].mass) * TIME_STEP;
    }
}

// Function to run the simulation for a specified number of steps
void runSimulation(int steps) {
    for (int i = 0; i < steps; i++) {
        updateVelocities();
        for (int j = 0; j < numBodies; j++) {
            updateBody(&bodies[j]);
        }
    }
}

// Function to print the current state of all bodies
void printState() {
    for (int i = 0; i < numBodies; i++) {
        printf("Body %d: Mass: %.2e kg, Position: (%.2f, %.2f, %.2f), Velocity: (%.2f, %.2f, %.2f)\n",
               i, bodies[i].mass, bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2],
               bodies[i].vel[0], bodies[i].vel[1], bodies[i].vel[2]);
    }
}

int main() {
    // Add example celestial bodies
    addBody(5.972e24, 0, 0, 0, 0, 0, 0); // Earth
    addBody(7.348e22, 384400000, 0, 0, 0, 1022, 0); // Moon in a circular orbit

    // Run the simulation for a certain number of steps
    int simulationSteps = 1000;
    runSimulation(simulationSteps);

    // Print the final state of all bodies
    printState();

    return 0;
}