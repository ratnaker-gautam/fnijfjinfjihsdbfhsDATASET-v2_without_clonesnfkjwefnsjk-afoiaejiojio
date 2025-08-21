//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant in N m^2 / kg^2

typedef struct {
    double mass;     // Mass in kg
    double x;        // X-coordinate in m
    double y;        // Y-coordinate in m
    double vx;       // X-velocity in m/s
    double vy;       // Y-velocity in m/s
} Body;

int main(void) {
    // Initialize the bodies
    Body bodies[] = {
        {1000, 0, 0, 0, 0},     // Sun
        {1, 1e8, 0, 0, 1000},  // Earth
        {1, 1.5e8, 0, 0, 800}, // Mars
        {1, 2e8, 0, 0, 600},   // Jupiter
    };

    // Set the simulation parameters
    double dt = 1000;    // Timestep in seconds
    int t_max = 1e6;    // Maximum time in seconds

    // Run the simulation
    for (int t = 0; t < t_max; t++) {
        // Calculate the forces on each body
        for (int i = 0; i < 4; i++) {
            for (int j = i + 1; j < 4; j++) {
                // Calculate the distance between the bodies
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double r = sqrt(dx * dx + dy * dy);

                // Calculate the force between the bodies
                double f = G * bodies[i].mass * bodies[j].mass / (r * r);

                // Calculate the acceleration on each body
                bodies[i].vx += f * dx / bodies[i].mass * dt;
                bodies[i].vy += f * dy / bodies[i].mass * dt;
                bodies[j].vx -= f * dx / bodies[j].mass * dt;
                bodies[j].vy -= f * dy / bodies[j].mass * dt;
            }
        }

        // Update the positions and velocities of the bodies
        for (int i = 0; i < 4; i++) {
            bodies[i].x += bodies[i].vx * dt;
            bodies[i].y += bodies[i].vy * dt;
        }
    }

    // Print the final positions of the bodies
    printf("Final positions of the bodies:\n");
    for (int i = 0; i < 4; i++) {
        printf("Body %d: (%.2f, %.2f)\n", i + 1, bodies[i].x, bodies[i].y);
    }

    return 0;
}