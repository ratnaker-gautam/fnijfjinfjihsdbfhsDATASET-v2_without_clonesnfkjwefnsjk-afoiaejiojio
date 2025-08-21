//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N_BODIES 10
#define G 6.674e-11

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} body_t;

void init_bodies(body_t *bodies) {
    int i;
    for (i = 0; i < N_BODIES; i++) {
        bodies[i].mass = (double)rand() / RAND_MAX * 100;
        bodies[i].x = (double)rand() / RAND_MAX * 1000 - 500;
        bodies[i].y = (double)rand() / RAND_MAX * 1000 - 500;
        bodies[i].z = (double)rand() / RAND_MAX * 1000 - 500;
        bodies[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        bodies[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        bodies[i].vz = (double)rand() / RAND_MAX * 10 - 5;
    }
}

void advance(body_t *bodies, double dt) {
    int i, j;
    double dx, dy, dz, r, f;

    for (i = 0; i < N_BODIES; i++) {
        bodies[i].vx += bodies[i].vy * dt;
        bodies[i].vy += bodies[i].vz * dt;
        bodies[i].vz += bodies[i].vx * dt;

        for (j = i + 1; j < N_BODIES; j++) {
            dx = bodies[j].x - bodies[i].x;
            dy = bodies[j].y - bodies[i].y;
            dz = bodies[j].z - bodies[i].z;
            r = sqrt(dx * dx + dy * dy + dz * dz);

            if (r > 0) {
                f = G * bodies[i].mass * bodies[j].mass / (r * r);
                bodies[i].vx -= dx * f;
                bodies[i].vy -= dy * f;
                bodies[i].vz -= dz * f;
                bodies[j].vx += dx * f;
                bodies[j].vy += dy * f;
                bodies[j].vz += dz * f;
            }
        }
    }
}

void print_bodies(body_t *bodies) {
    int i;
    for (i = 0; i < N_BODIES; i++) {
        printf("%d: (%.2f, %.2f, %.2f) -> (%.2f, %.2f, %.2f)\n",
               i, bodies[i].x, bodies[i].y, bodies[i].z,
               bodies[i].vx, bodies[i].vy, bodies[i].vz);
    }
}

int main(int argc, char *argv[]) {
    body_t bodies[N_BODIES];
    int i;
    double dt = 0.01;

    init_bodies(bodies);

    while (1) {
        advance(bodies, dt);
        print_bodies(bodies);
        sleep(1);
    }

    return 0;
}