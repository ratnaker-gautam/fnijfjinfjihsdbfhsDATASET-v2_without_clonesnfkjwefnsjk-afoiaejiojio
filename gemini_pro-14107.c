//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: unmistakable
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

Body sun = {
    1.989e30,
    0,
    0,
    0,
    0,
    0,
    0
};

Body earth = {
    5.972e24,
    1.5e11,
    0,
    0,
    0,
    30000,
    0
};

Body moon = {
    7.348e22,
    1.5e11 + 3.844e8,
    0,
    0,
    0,
    1200,
    0
};

void calculateForce(Body *body1, Body *body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double dz = body2->z - body1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * body1->mass * body2->mass / (r*r);
    body1->vx += f * dx / r;
    body1->vy += f * dy / r;
    body1->vz += f * dz / r;
}

void updatePosition(Body *body, double dt) {
    body->x += body->vx * dt;
    body->y += body->vy * dt;
    body->z += body->vz * dt;
}

int main() {
    double dt = 600;
    for (int i = 0; i < 10000; i++) {
        calculateForce(&sun, &earth);
        calculateForce(&sun, &moon);
        calculateForce(&earth, &moon);
        updatePosition(&sun, dt);
        updatePosition(&earth, dt);
        updatePosition(&moon, dt);
    }
    printf("Sun: (%.2f, %.2f, %.2f)\n", sun.x, sun.y, sun.z);
    printf("Earth: (%.2f, %.2f, %.2f)\n", earth.x, earth.y, earth.z);
    printf("Moon: (%.2f, %.2f, %.2f)\n", moon.x, moon.y, moon.z);
    return 0;
}