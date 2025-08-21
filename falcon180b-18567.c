//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_BODIES 100
#define G 6.674e-11
#define DAY 86400

typedef struct {
    double x, y, z, vx, vy, vz, mass;
} Body;

Body bodies[NUM_BODIES];

void init_bodies() {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = rand() % 2000 - 1000;
        bodies[i].y = rand() % 2000 - 1000;
        bodies[i].z = rand() % 2000 - 1000;
        bodies[i].vx = (rand() % 200 - 100) / 100.0;
        bodies[i].vy = (rand() % 200 - 100) / 100.0;
        bodies[i].vz = (rand() % 200 - 100) / 100.0;
        bodies[i].mass = rand() % 1000 + 1;
    }
}

void advance_time(double dt) {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i!= j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * bodies[i].mass * bodies[j].mass / (r * r);
                bodies[i].vx -= f * dx / r;
                bodies[i].vy -= f * dy / r;
                bodies[i].vz -= f * dz / r;
            }
        }
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

void print_bodies() {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("%f %f %f\n", bodies[i].x, bodies[i].y, bodies[i].z);
    }
}

int main() {
    srand(time(NULL));
    init_bodies();

    while (1) {
        advance_time(1.0);
        print_bodies();
        fflush(stdout);
        sleep(1);
    }

    return 0;
}