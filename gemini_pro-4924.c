//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)

typedef struct {
    double mass; // Mass (kg)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Body;

void update_forces(Body *bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double f = G * bodies[i].mass * bodies[j].mass / (r * r);
            bodies[i].vx += f * dx / r;
            bodies[i].vy += f * dy / r;
            bodies[j].vx -= f * dx / r;
            bodies[j].vy -= f * dy / r;
        }
    }
}

void update_positions(Body *bodies, int num_bodies, double dt) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }
}

int main() {
    // Initialize bodies
    Body bodies[] = {
        {1e24, 0, 0, 0, 0}, // Sun
        {5.972e24, 1.5e11, 0, 0, 30000}, // Earth
        {7.348e22, 2.28e11, 0, 0, 24000}, // Moon
        {1.899e27, -2.3e12, 0, 0, 13000}, // Jupiter
        {5.685e26, 7.5e11, 0, 0, 9000} // Saturn
    };
    int num_bodies = sizeof(bodies) / sizeof(Body);

    // Simulation parameters
    double dt = 3600; // Time step (s)
    double t = 0; // Time (s)
    int num_steps = 10000; // Number of time steps

    // Main simulation loop
    for (int i = 0; i < num_steps; i++) {
        update_forces(bodies, num_bodies);
        update_positions(bodies, num_bodies, dt);
        t += dt;

        // Print positions
        printf("Time: %f\n", t);
        for (int j = 0; j < num_bodies; j++) {
            printf("Body %d: (%.2f, %.2f)\n", j + 1, bodies[j].x, bodies[j].y);
        }
        printf("\n");
    }

    return 0;
}