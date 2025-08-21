//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

// Define constants
#define G 6.67430e-11 // gravitational constant
#define STEPS 10000  // number of simulation steps
#define TIME_STEP 0.1 // time step in seconds

// Define a structure for celestial bodies
typedef struct {
    char name[30];
    double mass; // in kg
    double position[2]; // x, y position in meters
    double velocity[2]; // vx, vy velocity in meters/second
} Body;

// Function to update the position of a body
void update_position(Body *body) {
    body->position[0] += body->velocity[0] * TIME_STEP;
    body->position[1] += body->velocity[1] * TIME_STEP;
}

// Function to calculate gravitational force
void calculate_gravity(Body *body1, Body *body2, double *force) {
    double dx = body2->position[0] - body1->position[0];
    double dy = body2->position[1] - body1->position[1];
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return; // Prevent division by zero

    double F = (G * body1->mass * body2->mass) / (distance * distance);
    force[0] = F * (dx / distance); // Force in x direction
    force[1] = F * (dy / distance); // Force in y direction
}

// Function to update the velocity based on force
void update_velocity(Body *body, double *force) {
    body->velocity[0] += (force[0] / body->mass) * TIME_STEP;
    body->velocity[1] += (force[1] / body->mass) * TIME_STEP;
}

// Function to display the simulation status
void display_bodies(Body *bodies, int num_bodies) {
    printf("\nPosition of bodies:\n");
    for (int i = 0; i < num_bodies; i++) {
        printf("%s: (%.2f, %.2f)\n", bodies[i].name, bodies[i].position[0], bodies[i].position[1]);
    }
    usleep(500000); // Sleep for 0.5 seconds before the next display
}

// Main function
int main() {
    // Initialize celestial bodies
    Body sun = {"Sun", 1.989e30, {0, 0}, {0, 0}};
    Body earth = {"Earth", 5.972e24, {1.496e11, 0}, {0, 29780}};
    
    Body bodies[2] = {sun, earth};

    // Simulation loop
    for (int step = 0; step < STEPS; step++) {
        double force[2] = {0, 0};

        // Calculate gravitational force between the bodies
        calculate_gravity(&bodies[0], &bodies[1], force);

        // Update velocities based on the computed force
        update_velocity(&bodies[1], force);

        // Update positions of the bodies
        for (int i = 0; i < 2; i++) {
            update_position(&bodies[i]);
        }

        // Display the current positions of the bodies
        display_bodies(bodies, 2);
    }

    return 0;
}