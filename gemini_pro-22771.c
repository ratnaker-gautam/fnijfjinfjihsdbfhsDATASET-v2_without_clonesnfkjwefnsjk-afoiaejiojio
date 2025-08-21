//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Defining the gravitational constant
#define G 6.67408e-11 // N m^2 / kg^2

// Structure to represent a celestial body
typedef struct {
    double mass;     // Mass in kilograms
    double radius;   // Radius in meters
    double x;        // X-coordinate in meters
    double y;        // Y-coordinate in meters
    double vx;       // X-component of velocity in meters per second
    double vy;       // Y-component of velocity in meters per second
} Body;

// Function to calculate the gravitational force between two bodies
void calculateGravitationalForce(Body *body1, Body *body2) {
    // Calculate the distance between the bodies
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the gravitational force
    double force = G * body1->mass * body2->mass / (distance * distance);

    // Calculate the unit vector pointing from body1 to body2
    double unit_x = dx / distance;
    double unit_y = dy / distance;

    // Apply the gravitational force to both bodies
    body1->vx -= force * unit_x / body1->mass;
    body1->vy -= force * unit_y / body1->mass;
    body2->vx += force * unit_x / body2->mass;
    body2->vy += force * unit_y / body2->mass;
}

// Function to update the positions and velocities of the bodies
void updateBodies(Body *bodies, int num_bodies, double dt) {
    // Update the positions
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }

    // Update the velocities
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            calculateGravitationalForce(&bodies[i], &bodies[j]);
        }
    }
}

// Function to print the positions of the bodies
void printBodies(Body *bodies, int num_bodies) {
    printf("Positions of the bodies:\n");
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d: (%.2f, %.2f)\n", i + 1, bodies[i].x, bodies[i].y);
    }
}

int main() {
    // Define the number of bodies
    int num_bodies = 3;

    // Define the bodies
    Body bodies[num_bodies];

    // Initialize the bodies
    bodies[0].mass = 1.0e24; // Sun
    bodies[0].radius = 6.96e8;
    bodies[0].x = 0.0;
    bodies[0].y = 0.0;
    bodies[0].vx = 0.0;
    bodies[0].vy = 0.0;

    bodies[1].mass = 5.97e24; // Earth
    bodies[1].radius = 6.37e6;
    bodies[1].x = 1.5e11;
    bodies[1].y = 0.0;
    bodies[1].vx = 0.0;
    bodies[1].vy = 30000;

    bodies[2].mass = 7.35e22; // Moon
    bodies[2].radius = 1.74e6;
    bodies[2].x = 1.5e11 + 3.84e8;
    bodies[2].y = 0.0;
    bodies[2].vx = 0.0;
    bodies[2].vy = 1000;

    // Define the time step
    double dt = 3600; // 1 hour

    // Simulate the motion of the bodies for 1 year
    for (int i = 0; i < 365 * 24; i++) {
        updateBodies(bodies, num_bodies, dt);
    }

    // Print the final positions of the bodies
    printBodies(bodies, num_bodies);

    return 0;
}