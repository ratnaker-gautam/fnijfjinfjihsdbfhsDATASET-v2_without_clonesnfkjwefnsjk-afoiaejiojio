//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: minimalist
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define N_BODIES 9
#define WIDTH 1000
#define HEIGHT 1000

typedef struct {
    double m;
    double x;
    double y;
    double vx;
    double vy;
} body;

void update_velocities(body *bodies, size_t n_bodies, double dt) {
    for (size_t i = 0; i < n_bodies; i++) {
        for (size_t j = i + 1; j < n_bodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double r2 = dx * dx + dy * dy;
            double r = sqrt(r2);
            double f = bodies[i].m * bodies[j].m / (r2 * r);
            bodies[i].vx += f * dx / r / bodies[i].m * dt;
            bodies[i].vy += f * dy / r / bodies[i].m * dt;
            bodies[j].vx -= f * dx / r / bodies[j].m * dt;
            bodies[j].vy -= f * dy / r / bodies[j].m * dt;
        }
    }
}

void update_positions(body *bodies, size_t n_bodies, double dt) {
    for (size_t i = 0; i < n_bodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }
}

int main() {
    body bodies[N_BODIES] = {
        {1e30, 0, 0, 0, 0}, // Sun
        {1e24, 0, 1e11, 0, 3e4}, // Mercury
        {5e24, -2e10, 0, 5e3, 0}, // Venus
        {6e24, 0, -2e11, 0, -8e3}, // Earth
        {2e24, 0, -3e11, 0, -1.5e4}, // Mars
        {7e24, -4e11, 0, -9e3, 0}, // Jupiter
        {2e25, 0, -5e11, 0, -7e3}, // Saturn
        {1e25, 0, -6e11, 0, -6e3}, // Uranus
        {2e25, 0, -7e11, 0, -5e3}, // Neptune
    };

    double dt = 1e3; // days
    double t = 0; // days

    while (true) {
        update_velocities(bodies, N_BODIES, dt);
        update_positions(bodies, N_BODIES, dt);
        t += dt;

        if (t >= 1e6) {
            break;
        }
    }

    for (size_t i = 0; i < N_BODIES; i++) {
        printf("%f %f\n", bodies[i].x, bodies[i].y);
    }

    return 0;
}