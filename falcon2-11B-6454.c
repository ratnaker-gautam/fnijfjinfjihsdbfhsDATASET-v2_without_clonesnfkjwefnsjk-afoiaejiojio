//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Particle {
    float x, y, z;
    float vx, vy, vz;
    float ax, ay, az;
};

void simulate_particle(struct Particle* particle, float dt) {
    particle->x += particle->vx * dt;
    particle->y += particle->vy * dt;
    particle->z += particle->vz * dt;
    particle->vx += particle->ax * dt;
    particle->vy += particle->ay * dt;
    particle->vz += particle->az * dt;
}

int main() {
    struct Particle p1;
    struct Particle p2;

    p1.x = 0.0f;
    p1.y = 0.0f;
    p1.z = 0.0f;
    p1.vx = 0.0f;
    p1.vy = 0.0f;
    p1.vz = 0.0f;
    p1.ax = 0.0f;
    p1.ay = 0.0f;
    p1.az = 0.0f;

    p2.x = 1.0f;
    p2.y = 0.0f;
    p2.z = 0.0f;
    p2.vx = 0.0f;
    p2.vy = 0.0f;
    p2.vz = 0.0f;
    p2.ax = 0.0f;
    p2.ay = 0.0f;
    p2.az = 0.0f;

    for (int i = 0; i < 1000; i++) {
        simulate_particle(&p1, 0.01f);
        simulate_particle(&p2, 0.01f);

        printf("Particle 1: (%f, %f, %f)\n", p1.x, p1.y, p1.z);
        printf("Particle 2: (%f, %f, %f)\n", p2.x, p2.y, p2.z);
    }

    return 0;
}