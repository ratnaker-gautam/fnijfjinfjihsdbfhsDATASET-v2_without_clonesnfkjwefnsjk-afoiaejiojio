//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11  // Universal gravitational constant
#define TIMESTEP 1.0   // Time step for the simulation in seconds

typedef struct {
    double x;       // X position
    double y;       // Y position
    double vx;      // X velocity
    double vy;      // Y velocity
    double mass;    // Mass of the body
    char name[50];  // Name of the celestial body
} Body;

void updateVelocity(Body *a, Body *b) {
    // Calculate the distance squared and distance between two bodies
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double distanceSquared = dx * dx + dy * dy;

    if (distanceSquared == 0) return;  // Prevent division by zero

    double distance = sqrt(distanceSquared);
    double force = G * (a->mass * b->mass) / distanceSquared;

    // Calculate acceleration components
    double ax = force * dx / (distance * a->mass);
    double ay = force * dy / (distance * a->mass);

    // Update the velocity of body 'a'
    a->vx += ax * TIMESTEP;
    a->vy += ay * TIMESTEP;
}

void updatePosition(Body *body) {
    // Update the position of the body based on its velocity
    body->x += body->vx * TIMESTEP;
    body->y += body->vy * TIMESTEP;
}

void printState(Body *bodies, int numBodies) {
    printf("Current state of the bodies:\n");
    for (int i = 0; i < numBodies; i++) {
        printf("%s: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n",
               bodies[i].name, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
    printf("\n");
}

int main() {
    // Create celestial bodies
    Body bodies[2];

    // Initialize Earth
    bodies[0].x = 0.0;  // X position
    bodies[0].y = 0.0;  // Y position
    bodies[0].vx = 0.0; // X velocity
    bodies[0].vy = 0.0; // Y velocity
    bodies[0].mass = 5.972e24; // Mass in kg
    snprintf(bodies[0].name, sizeof(bodies[0].name), "Earth");

    // Initialize Moon
    bodies[1].x = 384400000.0; // 384,400 km away from Earth
    bodies[1].y = 0.0;
    bodies[1].vx = 0.0;  // Assuming moon initially stationary
    bodies[1].vy = sqrt(G * bodies[0].mass / bodies[1].x); // Circular orbit velocity
    bodies[1].mass = 7.34767309e22; // Mass in kg
    snprintf(bodies[1].name, sizeof(bodies[1].name), "Moon");

    int simulationSteps = 10; // Number of simulation steps

    for (int step = 0; step < simulationSteps; step++) {
        // Update velocities
        updateVelocity(&bodies[0], &bodies[1]);
        updateVelocity(&bodies[1], &bodies[0]);

        // Update positions
        updatePosition(&bodies[0]);
        updatePosition(&bodies[1]);

        // Print state
        printState(bodies, 2);

        // Wait for a while before next update
        sleep(1); // Sleep for 1 second to observe changes
    }

    return 0;
}