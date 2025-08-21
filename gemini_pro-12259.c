//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

#define NUM_BODIES 9

Body bodies[] = {
    {1.989e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0}, // Sun
    {5.972e24, 0.0, 5.791e10, 0.0, 0.0, 12240.0, 0.0}, // Earth
    {7.348e22, 0.0, -3.598e12, 0.0, 0.0, 24070.0, 0.0}, // Moon
    {1.898e27, -2.279e12, 0.0, 0.0, 0.0, 0.0, 0.0}, // Venus
    {6.417e23, -1.518e11, 0.0, 0.0, 0.0, 0.0, 0.0}, // Mercury
    {1.083e26, 2.486e12, 0.0, 0.0, 0.0, 0.0, 0.0}, // Mars
    {1.86e25, -7.46e11, 0.0, 0.0, 0.0, 0.0, 0.0}, // Jupiter
    {5.68e26, 7.78e11, 0.0, 0.0, 0.0, 0.0, 0.0}, // Saturn
    {8.68e25, 1.433e12, 0.0, 0.0, 0.0, 0.0, 0.0}, // Uranus
    {1.02e26, 2.872e12, 0.0, 0.0, 0.0, 0.0, 0.0} // Neptune
};

double G = 6.674e-11; // Gravitational constant

void calculate_forces(Body *bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * bodies[i].mass * bodies[j].mass / (r * r);
            bodies[i].vx += f * dx / r;
            bodies[i].vy += f * dy / r;
            bodies[i].vz += f * dz / r;
            bodies[j].vx -= f * dx / r;
            bodies[j].vy -= f * dy / r;
            bodies[j].vz -= f * dz / r;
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

int main() {
    double dt = 86400.0; // 1 day
    int num_steps = 1000;

    for (int i = 0; i < num_steps; i++) {
        calculate_forces(bodies, NUM_BODIES);
        update_positions(bodies, NUM_BODIES, dt);
        printf("Step %d\n", i);
        for (int j = 0; j < NUM_BODIES; j++) {
            printf("Body %d: (%.2f, %.2f, %.2f)\n", j, bodies[j].x, bodies[j].y, bodies[j].z);
        }
        printf("\n");
    }

    return 0;
}