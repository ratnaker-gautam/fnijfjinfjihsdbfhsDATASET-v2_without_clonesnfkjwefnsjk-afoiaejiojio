//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_BODIES 100
#define G 9.81

typedef struct {
    double x, y, vx, vy, ax, ay;
    double mass;
} body;

body bodies[NUM_BODIES];

void init_bodies() {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x = rand() % 800 - 400;
        bodies[i].y = rand() % 600 - 300;
        bodies[i].vx = (rand() % 20 - 10) / 10.0;
        bodies[i].vy = (rand() % 20 - 10) / 10.0;
        bodies[i].ax = 0;
        bodies[i].ay = 0;
        bodies[i].mass = rand() % 10 + 1;
    }
}

void update_forces(int i) {
    for (int j = 0; j < NUM_BODIES; j++) {
        if (i!= j) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double f = G * bodies[i].mass * bodies[j].mass / (r * r);
            bodies[i].ax += dx * f;
            bodies[i].ay += dy * f;
        }
    }
}

void update_velocities(int i) {
    bodies[i].vx += bodies[i].ax;
    bodies[i].vy += bodies[i].ay;
    bodies[i].ax = 0;
    bodies[i].ay = 0;
}

void update_positions(int i) {
    bodies[i].x += bodies[i].vx;
    bodies[i].y += bodies[i].vy;
    if (bodies[i].x < 0) {
        bodies[i].x = 800 - bodies[i].x;
    } else if (bodies[i].x > 800) {
        bodies[i].x = bodies[i].x - 800;
    }
    if (bodies[i].y < 0) {
        bodies[i].y = 600 - bodies[i].y;
    } else if (bodies[i].y > 600) {
        bodies[i].y = bodies[i].y - 600;
    }
}

void simulate() {
    srand(time(NULL));
    init_bodies();

    while (1) {
        for (int i = 0; i < NUM_BODIES; i++) {
            update_forces(i);
            update_velocities(i);
            update_positions(i);
        }
        usleep(16667); // 60 fps
    }
}

int main() {
    simulate();
    return 0;
}