//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: romantic
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct CelestialBody {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} CelestialBody;

void calculate_acceleration(CelestialBody *body1, CelestialBody *body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double dz = body2->z - body1->z;

    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    double acceleration = G * body2->mass / distance * distance;

    body1->vx += acceleration * dx / body1->mass;
    body1->vy += acceleration * dy / body1->mass;
    body1->vz += acceleration * dz / body1->mass;
}

int main() {
    CelestialBody body1 = {
        .mass = 1e3,
        .x = 0,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    CelestialBody body2 = {
        .mass = 1e-3,
        .x = 10,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    for (int i = 0; i < 1000; i++) {
        calculate_acceleration(&body1, &body2);

        body1.x += body1.vx * 0.01;
        body1.y += body1.vy * 0.01;
        body1.z += body1.vz * 0.01;

        body2.x += body2.vx * 0.01;
        body2.y += body2.vy * 0.01;
        body2.z += body2.vz * 0.01;
    }

    printf("The distance between the two bodies after 1000 iterations is: %.2f units\n", sqrt(pow(body1.x - body2.x, 2) + pow(body1.y - body2.y, 2) + pow(body1.z - body2.z, 2)) * 1000);

    return 0;
}