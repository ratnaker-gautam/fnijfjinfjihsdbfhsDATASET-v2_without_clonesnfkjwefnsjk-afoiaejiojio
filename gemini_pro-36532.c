//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define MASS_EARTH 5.972e24 // Mass of the Earth (kg)
#define RADIUS_EARTH 6.371e6 // Radius of the Earth (m)
#define NUM_BODIES 100 // Number of bodies to simulate

typedef struct {
    double mass; // Mass of the body (kg)
    double x; // x-coordinate of the body (m)
    double y; // y-coordinate of the body (m)
    double z; // z-coordinate of the body (m)
    double vx; // x-component of the body's velocity (m/s)
    double vy; // y-component of the body's velocity (m/s)
    double vz; // z-component of the body's velocity (m/s)
} Body;

// Function to calculate the gravitational force between two bodies
void calcGravity(Body *body1, Body *body2) {
    // Calculate the distance between the two bodies
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double dz = body2->z - body1->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double force = G * body1->mass * body2->mass / (distance * distance);

    // Calculate the direction of the force
    double fx = force * dx / distance;
    double fy = force * dy / distance;
    double fz = force * dz / distance;

    // Apply the force to the two bodies
    body1->vx += fx / body1->mass;
    body1->vy += fy / body1->mass;
    body1->vz += fz / body1->mass;
    body2->vx -= fx / body2->mass;
    body2->vy -= fy / body2->mass;
    body2->vz -= fz / body2->mass;
}

// Function to update the positions and velocities of the bodies
void updateBodies(Body *bodies, int numBodies, double dt) {
    // Update the positions of the bodies
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }

    // Update the velocities of the bodies
    for (int i = 0; i < numBodies; i++) {
        for (int j = i + 1; j < numBodies; j++) {
            calcGravity(&bodies[i], &bodies[j]);
        }
    }
}

// Main function
int main() {
    // Create an array of bodies
    Body bodies[NUM_BODIES];

    // Initialize the bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = rand() % 10000000; // Random mass between 0 and 10,000,000 kg
        bodies[i].x = rand() % 1000000000; // Random x-coordinate between 0 and 1,000,000,000 m
        bodies[i].y = rand() % 1000000000; // Random y-coordinate between 0 and 1,000,000,000 m
        bodies[i].z = rand() % 1000000000; // Random z-coordinate between 0 and 1,000,000,000 m
        bodies[i].vx = 0; // Initial velocity is zero
        bodies[i].vy = 0; // Initial velocity is zero
        bodies[i].vz = 0; // Initial velocity is zero
    }

    // Set the time step
    double dt = 0.01; // 0.01 seconds

    // Run the simulation for 1000 steps
    for (int i = 0; i < 1000; i++) {
        // Update the bodies
        updateBodies(bodies, NUM_BODIES, dt);
    }

    // Print the positions and velocities of the bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d:\n", i);
        printf("  Mass: %.2f kg\n", bodies[i].mass);
        printf("  Position: (%.2f, %.2f, %.2f) m\n", bodies[i].x, bodies[i].y, bodies[i].z);
        printf("  Velocity: (%.2f, %.2f, %.2f) m/s\n", bodies[i].vx, bodies[i].vy, bodies[i].vz);
        printf("\n");
    }

    return 0;
}