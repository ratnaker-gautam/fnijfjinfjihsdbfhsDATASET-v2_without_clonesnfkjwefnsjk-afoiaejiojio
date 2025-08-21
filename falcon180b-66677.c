//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.81
#define DELTA_T 0.01
#define NUM_BODIES 10

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} body_t;

void init_bodies(body_t bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = 1.0;
        bodies[i].x = rand() % 100;
        bodies[i].y = rand() % 100;
        bodies[i].z = rand() % 100;
        bodies[i].vx = 0.0;
        bodies[i].vy = 0.0;
        bodies[i].vz = 0.0;
    }
}

void apply_gravity(body_t bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double distance = sqrt(dx * dx + dy * dy + dz * dz);
            double force_x = -dx * GRAVITY / (distance * distance);
            double force_y = -dy * GRAVITY / (distance * distance);
            double force_z = -dz * GRAVITY / (distance * distance);
            bodies[i].vx += force_x * DELTA_T;
            bodies[i].vy += force_y * DELTA_T;
            bodies[i].vz += force_z * DELTA_T;
        }
    }
}

void update_positions(body_t bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * DELTA_T;
        bodies[i].y += bodies[i].vy * DELTA_T;
        bodies[i].z += bodies[i].vz * DELTA_T;
    }
}

int main() {
    body_t bodies[NUM_BODIES];
    init_bodies(bodies);

    while (1) {
        apply_gravity(bodies, NUM_BODIES);
        update_positions(bodies, NUM_BODIES);
        for (int i = 0; i < NUM_BODIES; i++) {
            printf("Body %d: (%f, %f, %f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
        }
        sleep(1);
    }

    return 0;
}