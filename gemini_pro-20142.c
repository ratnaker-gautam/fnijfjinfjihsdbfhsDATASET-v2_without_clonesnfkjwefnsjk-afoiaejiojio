//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: sophisticated
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct {
    double mass;
    double radius;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} body;

body bodies[] = {
    {1.989e30, 6.96e8, 0, 0, 0, 0, 0, 0}, // Sun
    {5.972e24, 6.37e6, 0, 0, 1.496e11, 0, 30000, 0}, // Earth
    {7.348e22, 6.05e6, 0, 0, 2.279e11, 0, 24000, 0}, // Venus
    {1.899e27, 6.99e7, 0, 0, 7.78e11, 0, 13000, 0}, // Jupiter
    {5.685e26, 6.02e7, 0, 0, 1.434e12, 0, 9000, 0}, // Saturn
    {8.683e25, 5.11e7, 0, 0, 2.875e12, 0, 6000, 0}, // Uranus
    {1.024e26, 4.86e7, 0, 0, 4.498e12, 0, 5000, 0}, // Neptune
};

int num_bodies = sizeof(bodies) / sizeof(body);

void update_positions(double dt) {
    for (int i = 0; i < num_bodies; i++) {
        double ax = 0, ay = 0, az = 0;
        for (int j = 0; j < num_bodies; j++) {
            if (i == j) continue;
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * bodies[i].mass * bodies[j].mass / (r * r * r);
            ax += f * dx / r;
            ay += f * dy / r;
            az += f * dz / r;
        }
        bodies[i].x += bodies[i].vx * dt + 0.5 * ax * dt * dt;
        bodies[i].y += bodies[i].vy * dt + 0.5 * ay * dt * dt;
        bodies[i].z += bodies[i].vz * dt + 0.5 * az * dt * dt;
    }
}

void update_velocities(double dt) {
    for (int i = 0; i < num_bodies; i++) {
        double ax = 0, ay = 0, az = 0;
        for (int j = 0; j < num_bodies; j++) {
            if (i == j) continue;
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * bodies[i].mass * bodies[j].mass / (r * r * r);
            ax += f * dx / r;
            ay += f * dy / r;
            az += f * dz / r;
        }
        bodies[i].vx += ax * dt;
        bodies[i].vy += ay * dt;
        bodies[i].vz += az * dt;
    }
}

int main() {
    double dt = 3600; // 1 hour
    double t = 0;
    while (t < 1e8) {
        update_positions(dt);
        update_velocities(dt);
        t += dt;
        printf("%f\n", t);
        for (int i = 0; i < num_bodies; i++) {
            printf("%f %f %f\n", bodies[i].x, bodies[i].y, bodies[i].z);
        }
    }
    return 0;
}