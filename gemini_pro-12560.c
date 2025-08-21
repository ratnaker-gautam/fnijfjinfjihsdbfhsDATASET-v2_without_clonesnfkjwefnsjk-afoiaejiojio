//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant
#define DT 3600 // Timestep (in seconds)

typedef struct {
    double mass; // Mass (in kilograms)
    double x, y, z; // Position (in meters)
    double vx, vy, vz; // Velocity (in meters per second)
} Body;

// Function to calculate the gravitational force between two bodies
void calc_force(Body *body1, Body *body2) {
    // Calculate the distance between the two bodies
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double dz = body2->z - body1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double f_x = G * body1->mass * body2->mass * dx / (r * r * r);
    double f_y = G * body1->mass * body2->mass * dy / (r * r * r);
    double f_z = G * body1->mass * body2->mass * dz / (r * r * r);

    // Apply the force to the first body
    body1->vx += f_x * DT / body1->mass;
    body1->vy += f_y * DT / body1->mass;
    body1->vz += f_z * DT / body1->mass;

    // Apply the force to the second body (in the opposite direction)
    body2->vx -= f_x * DT / body2->mass;
    body2->vy -= f_y * DT / body2->mass;
    body2->vz -= f_z * DT / body2->mass;
}

int main() {
    // Create an array of bodies
    Body bodies[] = {
        {1e24, 0, 0, 0, 0, 0, 0}, // Sun
        {5.972e24, 1e11, 0, 0, 0, 29.78e3, 0}, // Earth
        {7.348e22, 2e11, 0, 0, 0, 24.13e3, 0}, // Mars
        {1.899e27, 4e11, 0, 0, 0, 13.07e3, 0}, // Jupiter
        {5.685e26, 5e11, 0, 0, 0, 9.69e3, 0}, // Saturn
        {8.683e25, 6e11, 0, 0, 0, 6.84e3, 0}, // Uranus
        {1.024e26, 7e11, 0, 0, 0, 5.43e3, 0} // Neptune
    };

    // Number of bodies
    int n_bodies = sizeof(bodies) / sizeof(Body);

    // Simulation time (in days)
    int t_days = 365;

    // Run the simulation
    for (int t = 0; t < t_days; t++) {
        for (int i = 0; i < n_bodies; i++) {
            for (int j = i + 1; j < n_bodies; j++) {
                calc_force(&bodies[i], &bodies[j]);
            }
        }

        // Update the positions and velocities of the bodies
        for (int i = 0; i < n_bodies; i++) {
            bodies[i].x += bodies[i].vx * DT;
            bodies[i].y += bodies[i].vy * DT;
            bodies[i].z += bodies[i].vz * DT;
        }
    }

    // Print the positions of the bodies
    for (int i = 0; i < n_bodies; i++) {
        printf("Body %d: (%.2e, %.2e, %.2e)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    return 0;
}