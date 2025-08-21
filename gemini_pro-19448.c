//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>

typedef struct {
    float mass;
    float x, y, vx, vy;
} Body;

#define NUM_BODIES 1000
Body bodies[NUM_BODIES];

void initBodies() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = 1.0;
        bodies[i].x = 200.0 * (drand48() - 0.5);
        bodies[i].y = 200.0 * (drand48() - 0.5);
        bodies[i].vx = 0.0;
        bodies[i].vy = 0.0;
    }
}

void updateBodies(float dt) {
    for (int i = 0; i < NUM_BODIES; i++) {
        float ax = 0.0, ay = 0.0;
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i == j) continue;
            float dx = bodies[j].x - bodies[i].x;
            float dy = bodies[j].y - bodies[i].y;
            float r2 = dx * dx + dy * dy;
            float r3 = r2 * sqrtf(r2);
            ax += bodies[j].mass * dx / r3;
            ay += bodies[j].mass * dy / r3;
        }
        bodies[i].vx += ax * dt;
        bodies[i].vy += ay * dt;
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }
}

void drawBodies() {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("%f %f\n", bodies[i].x, bodies[i].y);
    }
}

int main() {
    initBodies();

    for (int i = 0; i < 10000; i++) {
        updateBodies(0.01);
        drawBodies();
    }

    return 0;
}