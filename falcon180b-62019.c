//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define TIME_STEP 0.01
#define NUM_BODIES 10

struct body {
    double mass, x, y, vx, vy, ax, ay;
};

void apply_forces(struct body *bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double r = sqrt(dx*dx + dy*dy);
            double force_mag = G * bodies[i].mass * bodies[j].mass / (r*r);
            double fx = force_mag * dx / r;
            double fy = force_mag * dy / r;
            bodies[i].ax -= fx;
            bodies[i].ay -= fy;
            bodies[j].ax += fx;
            bodies[j].ay += fy;
        }
    }
}

void update_positions(struct body *bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].vx += bodies[i].ax * TIME_STEP;
        bodies[i].vy += bodies[i].ay * TIME_STEP;
        bodies[i].x += bodies[i].vx * TIME_STEP;
        bodies[i].y += bodies[i].vy * TIME_STEP;
    }
}

int main() {
    struct body bodies[NUM_BODIES];
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = rand() % 10000 + 1;
        bodies[i].x = rand() % 800 - 400;
        bodies[i].y = rand() % 600 - 300;
        bodies[i].vx = (rand() % 200 - 100) / 50.0;
        bodies[i].vy = (rand() % 200 - 100) / 50.0;
    }

    int num_steps = 1000;
    for (int i = 0; i < num_steps; i++) {
        apply_forces(bodies, NUM_BODIES);
        update_positions(bodies, NUM_BODIES);
    }

    return 0;
}