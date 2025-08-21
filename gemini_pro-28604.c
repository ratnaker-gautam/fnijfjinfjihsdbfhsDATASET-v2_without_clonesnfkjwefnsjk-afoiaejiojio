//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant in m^3 kg^-1 s^-2
#define M_EARTH 5.972e24 // Mass of the Earth in kg
#define R_EARTH 6.371e6 // Radius of the Earth in m
#define DT 10 // Time step in seconds

// Structure to represent a body
typedef struct {
    double mass; // Mass in kg
    double x; // X-coordinate in m
    double y; // Y-coordinate in m
    double z; // Z-coordinate in m
    double vx; // X-velocity in m/s
    double vy; // Y-velocity in m/s
    double vz; // Z-velocity in m/s
} Body;

// Function to calculate the gravitational force between two bodies
void calculate_force(Body *body1, Body *body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double dz = body2->z - body1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * body1->mass * body2->mass / (r * r);
    body1->vx += f * dx / r * DT;
    body1->vy += f * dy / r * DT;
    body1->vz += f * dz / r * DT;
    body2->vx -= f * dx / r * DT;
    body2->vy -= f * dy / r * DT;
    body2->vz -= f * dz / r * DT;
}

// Function to update the positions and velocities of all bodies
void update_bodies(Body *bodies, int n) {
    for (int i = 0; i < n; i++) {
        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;
        bodies[i].z += bodies[i].vz * DT;
    }
}

// Main function
int main() {
    // Create an array of bodies
    Body bodies[] = {
        {M_EARTH, 0, 0, 0, 0, 0, 0}, // Earth
        {5.972e22, 3.844e8, 0, 0, 0, 12218.6, 0}, // Moon
        {1.898e27, -1.496e11, 0, 0, 0, -30772.6, 0}, // Sun
    };

    // Number of bodies
    int n = sizeof(bodies) / sizeof(bodies[0]);

    // Run the simulation for a number of time steps
    for (int i = 0; i < 10000; i++) {
        // Calculate the gravitational force between all pairs of bodies
        for (int j = 0; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                calculate_force(&bodies[j], &bodies[k]);
            }
        }

        // Update the positions and velocities of all bodies
        update_bodies(bodies, n);
    }

    // Print the final positions and velocities of all bodies
    for (int i = 0; i < n; i++) {
        printf("Body %d:\n", i);
        printf("    Mass: %e kg\n", bodies[i].mass);
        printf("    Position: (%e, %e, %e) m\n", bodies[i].x, bodies[i].y, bodies[i].z);
        printf("    Velocity: (%e, %e, %e) m/s\n", bodies[i].vx, bodies[i].vy, bodies[i].vz);
    }

    return 0;
}