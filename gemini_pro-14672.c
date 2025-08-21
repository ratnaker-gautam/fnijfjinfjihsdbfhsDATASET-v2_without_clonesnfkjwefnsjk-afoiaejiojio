//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.67408e-11

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Body;

Body bodies[] = {
    {1.989e30, 0, 0, 0, 0, 0, 0}, // Sun
    {5.972e24, 0, 0, 0.387e9, 0, 29.78e3, 0}, // Earth
    {7.349e22, 0, 0, -0.728e9, 0, 12.44e3, 0}, // Venus
    {6.419e23, 0, 0, 1.524e9, 0, 9.67e3, 0}, // Mars
    {1.899e27, 0, 0, 2.479e9, 0, 5.43e3, 0}, // Jupiter
    {5.685e26, 0, 0, 7.785e9, 0, 4.74e3, 0}, // Saturn
    {8.683e25, 0, 0, 1.434e9, 0, 3.55e3, 0}, // Uranus
    {1.024e26, 0, 0, 2.871e9, 0, 2.48e3, 0}, // Neptune
};

const int num_bodies = sizeof(bodies) / sizeof(Body);

void calculate_forces(Body *bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].vx = 0;
        bodies[i].vy = 0;
        bodies[i].vz = 0;
        for (int j = 0; j < num_bodies; j++) {
            if (i == j) continue;
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * bodies[i].mass * bodies[j].mass / (r * r);
            bodies[i].vx += f * dx / r;
            bodies[i].vy += f * dy / r;
            bodies[i].vz += f * dz / r;
        }
    }
}

void update_positions(Body *bodies, int num_bodies, double dt) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

void print_positions(Body *bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d: (%lf, %lf, %lf)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }
}

int main() {
    double dt = 1e3; // Time step in seconds
    int num_steps = 10000; // Number of time steps

    for (int i = 0; i < num_steps; i++) {
        calculate_forces(bodies, num_bodies);
        update_positions(bodies, num_bodies, dt);
    }

    print_positions(bodies, num_bodies);

    return 0;
}