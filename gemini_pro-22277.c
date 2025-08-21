//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_BODIES 9

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} body_t;

double G = 6.67408e-11;  // Gravitational constant (m^3 kg^-1 s^-2)

void calculate_forces(body_t *bodies) {
    for (int i = 0; i < NUM_BODIES; i++) {
        double fx = 0, fy = 0, fz = 0;
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i == j) continue;
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r2 = dx*dx + dy*dy + dz*dz;
            double r = sqrt(r2);
            double f = G * bodies[i].mass * bodies[j].mass / r2;
            fx += f * dx / r;
            fy += f * dy / r;
            fz += f * dz / r;
        }
        bodies[i].vx += fx / bodies[i].mass * 1;  // Time step = 1
        bodies[i].vy += fy / bodies[i].mass * 1;
        bodies[i].vz += fz / bodies[i].mass * 1;
    }
}

void update_positions(body_t *bodies) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * 1;  // Time step = 1
        bodies[i].y += bodies[i].vy * 1;
        bodies[i].z += bodies[i].vz * 1;
    }
}

int main() {
    body_t bodies[] = {
        {1.9891e30, 0, 0, 0, 0, 0, 0},  // Sun
        {3.302e23, 5.79e10, 0, 0, 0, 12600, 0},  // Mercury
        {4.867e24, 1.082e11, 0, 0, 0, 35000, 0},  // Venus
        {5.972e24, 1.496e11, 0, 0, 0, 29800, 0},  // Earth
        {0.6417e24, 2.279e11, 0, 0, 0, 24100, 0},  // Mars
        {1.899e27, 7.784e11, 0, 0, 0, 13260, 0},  // Jupiter
        {5.684e26, 1.433e12, 0, 0, 0, 9700, 0},  // Saturn
        {8.683e25, 2.872e12, 0, 0, 0, 6800, 0},  // Uranus
        {1.024e26, 4.495e12, 0, 0, 0, 5400, 0}   // Neptune
    };

    for (int i = 0; i < 10000; i++) {
        calculate_forces(bodies);
        update_positions(bodies);
    }

    for (int i = 0; i < NUM_BODIES; i++) {
        printf("%d: %.2f, %.2f, %.2f\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    return 0;
}