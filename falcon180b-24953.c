//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIZE 100
#define GRAVITY 0.1
#define DAMPING 0.95
#define TIME_STEP 0.01

typedef struct {
    double x, y, vx, vy;
    int color;
} Particle;

Particle particles[SIZE];

void draw_particle(Particle p) {
    printf("*");
}

void update_particle(Particle* p, int i, double dt) {
    double ax = 0, ay = GRAVITY;
    double vx = p->vx, vy = p->vy;
    double x = p->x, y = p->y;

    if (i == 0) {
        ax = -1;
    } else if (i == SIZE - 1) {
        ax = 1;
    }

    vx += ax * dt;
    vy += ay * dt;

    x += vx * dt;
    y += vy * dt;

    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        particles[i].x = rand() % 100;
        particles[i].y = rand() % 100;
        particles[i].vx = (rand() % 201) - 100;
        particles[i].vy = (rand() % 201) - 100;
        particles[i].color = rand() % 7;
    }

    for (int t = 0; t < 1000; t++) {
        for (int i = 0; i < SIZE; i++) {
            update_particle(&particles[i], i, TIME_STEP);
        }

        system("clear");
        for (int i = 0; i < SIZE; i++) {
            draw_particle(particles[i]);
        }
    }

    return 0;
}