//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11  // Gravitational constant
#define DT 1        // Time step
#define N_BODIES 10 // Number of bodies

typedef struct {
    double mass;   // Mass
    double pos[3]; // Position
    double vel[3]; // Velocity
} body_t;

void update_forces(body_t *bodies, int n_bodies) {
    for (int i = 0; i < n_bodies; i++) {
        for (int j = i + 1; j < n_bodies; j++) {
            double dx = bodies[i].pos[0] - bodies[j].pos[0];
            double dy = bodies[i].pos[1] - bodies[j].pos[1];
            double dz = bodies[i].pos[2] - bodies[j].pos[2];
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * bodies[i].mass * bodies[j].mass / (r * r);
            bodies[i].vel[0] += f * dx / r * DT;
            bodies[i].vel[1] += f * dy / r * DT;
            bodies[i].vel[2] += f * dz / r * DT;
            bodies[j].vel[0] -= f * dx / r * DT;
            bodies[j].vel[1] -= f * dy / r * DT;
            bodies[j].vel[2] -= f * dz / r * DT;
        }
    }
}

void update_positions(body_t *bodies, int n_bodies) {
    for (int i = 0; i < n_bodies; i++) {
        bodies[i].pos[0] += bodies[i].vel[0] * DT;
        bodies[i].pos[1] += bodies[i].vel[1] * DT;
        bodies[i].pos[2] += bodies[i].vel[2] * DT;
    }
}

int main(void) {
    body_t bodies[N_BODIES] = {
        {1e30, {0, 0, 0}, {0, 0, 0}},      // Sun
        {1e24, {1e11, 0, 0}, {0, -1e4, 0}}, // Mercury
        {5.97e24, {1.5e11, 0, 0}, {0, -7e3, 0}},  // Earth
        {1.899e27, {2.3e11, 0, 0}, {0, -4e3, 0}}, // Jupiter
        {5.68e26, {3.1e11, 0, 0}, {0, -3e3, 0}}, // Saturn
        {8.68e25, {4.5e11, 0, 0}, {0, -2e3, 0}}, // Uranus
        {1.02e26, {6e11, 0, 0}, {0, -1e3, 0}},   // Neptune
        {1.7e25, {9e11, 0, 0}, {0, -7e2, 0}},   // Pluto
        {1e22, {1e12, 0, 0}, {0, -5e2, 0}},  // Moon
        {2e21, {1.1e12, 0, 0}, {0, -4e2, 0}}, // Io
    };

    for (int i = 0; i < 10000; i++) {
        update_forces(bodies, N_BODIES);
        update_positions(bodies, N_BODIES);
    }

    for (int i = 0; i < N_BODIES; i++) {
        printf("Body %d: pos=(%g, %g, %g), vel=(%g, %g, %g)\n",
               i, bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2],
               bodies[i].vel[0], bodies[i].vel[1], bodies[i].vel[2]);
    }

    return 0;
}