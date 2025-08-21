//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Particle;

const double G = 6.674e-11; // Gravitational constant

void updateVelocity(Particle *p, Particle *q, double dt) {
    double dx = q->x - p->x;
    double dy = q->y - p->y;
    double dz = q->z - p->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double force = G * p->mass * q->mass / (r * r * r);
    p->vx += force * dx / p->mass * dt;
    p->vy += force * dy / p->mass * dt;
    p->vz += force * dz / p->mass * dt;
}

void updatePosition(Particle *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

int main() {
    // Initialize particles
    Particle sun = {1.989e30, 0, 0, 0, 0, 0, 0};
    Particle earth = {5.972e24, 1.5e11, 0, 0, 0, 30000, 0};
    Particle moon = {7.348e22, 3.844e8, 0, 0, 0, 0, 1000};

    // Initialize time step
    double dt = 3600; // 1 hour

    // Run simulation for 1 year
    int days = 365;
    for (int i = 0; i < days; i++) {
        updateVelocity(&earth, &sun, dt);
        updatePosition(&earth, dt);
        updateVelocity(&moon, &earth, dt);
        updatePosition(&moon, dt);
    }

    // Print final positions
    printf("Earth: (%lf, %lf, %lf)\n", earth.x, earth.y, earth.z);
    printf("Moon: (%lf, %lf, %lf)\n", moon.x, moon.y, moon.z);

    return 0;
}