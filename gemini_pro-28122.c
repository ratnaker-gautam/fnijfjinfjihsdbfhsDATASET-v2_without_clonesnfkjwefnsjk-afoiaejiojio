//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define G 6.67e-11 // Gravitational constant (N m^2 / kg^2)

// Body struct to store mass and position
typedef struct {
    double mass;
    double pos[3];
    double vel[3];
} Body;

// Function to calculate the force between two bodies
void calculate_force(Body *body1, Body *body2, double *force) {
    // Calculate the distance between the bodies
    double dx = body2->pos[0] - body1->pos[0];
    double dy = body2->pos[1] - body1->pos[1];
    double dz = body2->pos[2] - body1->pos[2];
    double distance = sqrt(dx*dx + dy*dy + dz*dz);

    // Calculate the force between the bodies
    *force = (G * body1->mass * body2->mass) / (distance * distance);
}

// Function to update the position and velocity of a body based on the force acting on it
void update_body(Body *body, double force, double dt) {
    // Calculate the acceleration of the body
    double acceleration = force / body->mass;

    // Update the velocity of the body
    body->vel[0] += acceleration * dt;
    body->vel[1] += acceleration * dt;
    body->vel[2] += acceleration * dt;

    // Update the position of the body
    body->pos[0] += body->vel[0] * dt;
    body->pos[1] += body->vel[1] * dt;
    body->pos[2] += body->vel[2] * dt;
}

// Main function
int main() {
    // Define the number of bodies and the simulation time
    int num_bodies = 3;
    double simulation_time = 1000.0;

    // Define the bodies
    Body bodies[] = {
        {1.0, {0.0, 0.0, 0.0}, {0.0, 0.0, 0.0}},
        {1.0, {1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}},
        {1.0, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}}
    };

    // Define the time step
    double dt = 0.01;

    // Run the simulation
    for (double t = 0.0; t < simulation_time; t += dt) {
        // Calculate the forces between all pairs of bodies
        for (int i = 0; i < num_bodies; i++) {
            for (int j = i + 1; j < num_bodies; j++) {
                double force;
                calculate_force(&bodies[i], &bodies[j], &force);

                // Update the bodies based on the forces
                update_body(&bodies[i], force, dt);
                update_body(&bodies[j], force, dt);
            }
        }

        // Print the positions of the bodies
        for (int i = 0; i < num_bodies; i++) {
            printf("Body %d: (%f, %f, %f)\n", i, bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2]);
        }

        printf("\n");
    }

    return 0;
}