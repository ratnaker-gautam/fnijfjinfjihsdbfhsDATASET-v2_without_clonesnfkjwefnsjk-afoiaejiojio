//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant in N m^2 kg^-2
#define DT 0.01 // Time step in seconds
#define NUM_BODIES 10 // Number of bodies in the simulation

// Structure to represent a body in the simulation
typedef struct {
    double mass; // Mass of the body in kilograms
    double x; // x-coordinate of the body in meters
    double y; // y-coordinate of the body in meters
    double vx; // x-velocity of the body in meters per second
    double vy; // y-velocity of the body in meters per second
} body;

// Function to calculate the gravitational force between two bodies
void calculate_gravitational_force(body *body1, body *body2) {
    // Calculate the distance between the two bodies
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the gravitational force between the two bodies
    double force = G * body1->mass * body2->mass / (distance * distance);

    // Calculate the x and y components of the gravitational force
    double force_x = force * dx / distance;
    double force_y = force * dy / distance;

    // Apply the gravitational force to the two bodies
    body1->vx -= force_x / body1->mass * DT;
    body1->vy -= force_y / body1->mass * DT;
    body2->vx += force_x / body2->mass * DT;
    body2->vy += force_y / body2->mass * DT;
}

// Function to update the positions and velocities of the bodies in the simulation
void update_bodies(body *bodies) {
    // Update the positions of the bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;
    }

    // Update the velocities of the bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = i + 1; j < NUM_BODIES; j++) {
            calculate_gravitational_force(&bodies[i], &bodies[j]);
        }
    }
}

// Main function
int main() {
    // Create an array of bodies
    body bodies[NUM_BODIES];

    // Initialize the bodies
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = 1.0;
        bodies[i].x = 0.0;
        bodies[i].y = 0.0;
        bodies[i].vx = 0.0;
        bodies[i].vy = 0.0;
    }

    // Run the simulation for a number of time steps
    for (int i = 0; i < 1000; i++) {
        // Update the bodies
        update_bodies(bodies);

        // Print the positions of the bodies
        for (int i = 0; i < NUM_BODIES; i++) {
            printf("Body %d: (%.2f, %.2f)\n", i, bodies[i].x, bodies[i].y);
        }

        // Wait for a short period of time
        usleep(100000);
    }

    return 0;
}