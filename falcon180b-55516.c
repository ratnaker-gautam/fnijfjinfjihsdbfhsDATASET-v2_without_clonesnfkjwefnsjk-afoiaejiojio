//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.81
#define DAMPING 0.1
#define TIME_STEP 0.01

struct Particle {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
};

void update_position(struct Particle *particle, double dt) {
    particle->x += particle->vx * dt;
    particle->y += particle->vy * dt;
    particle->z += particle->vz * dt;
}

void update_velocity(struct Particle *particle, double dt) {
    particle->vx += particle->ax * dt;
    particle->vy += particle->ay * dt;
    particle->vz += particle->az * dt;
}

void apply_forces(struct Particle *particle, double dt) {
    particle->ax = 0;
    particle->ay = GRAVITY;
    particle->az = 0;
}

void apply_damping(struct Particle *particle, double dt) {
    particle->vx *= (1 - DAMPING);
    particle->vy *= (1 - DAMPING);
    particle->vz *= (1 - DAMPING);
}

int main() {
    srand(time(NULL));
    struct Particle particle = {0};
    particle.x = rand() % 100;
    particle.y = rand() % 100;
    particle.z = rand() % 100;

    double dt = TIME_STEP;

    while (1) {
        apply_forces(&particle, dt);
        apply_damping(&particle, dt);

        update_velocity(&particle, dt);
        update_position(&particle, dt);

        printf("Particle position: (%f, %f, %f)\n", particle.x, particle.y, particle.z);
        fflush(stdout);

        usleep(100000);
    }

    return 0;
}