//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: systematic
#include <stdio.h>
#include <math.h>

#define PI 3.14159265359

typedef struct {
    double x;
    double vx;
} Particle;

double potential(double x) {
    return -exp(-x*x);
}

void runge_kutta(Particle *particle, double dt) {
    double k1x = dt * particle->vx;
    double k1vx = dt * potential(particle->x) / 2;

    particle->x += k1x;
    particle->vx += k1vx;

    k1x = dt * particle->vx;
    k1vx = dt * potential(particle->x) / 2;

    particle->x += k1x;
    particle->vx += k1vx;

    k1x = dt * particle->vx;
    k1vx = dt * potential(particle->x) / 2;

    particle->x += k1x;
    particle->vx += k1vx;

    particle->vx *= 0.5;
    particle->x += particle->vx * dt;
}

int main() {
    Particle particle;
    particle.x = 0;
    particle.vx = 1;

    double dt = 0.01;

    for (int i = 0; i < 1000; i++) {
        runge_kutta(&particle, dt);
        printf("%.6f %.6f\n", particle.x, particle.vx);
    }

    return 0;
}