//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define WIDTH 80
#define HEIGHT 80

typedef struct {
    double x, y, vx, vy;
} particle_t;

particle_t particles[10];
double gravity = 0.1;

void verlet(particle_t *p, double dt) {
    particle_t old = *p;
    double fx = 0, fy = 0;

    p->x += p->vx * dt + 0.5 * dt * dt * fx;
    p->y += p->vy * dt + 0.5 * dt * dt * fy;

    fx = -gravity;
    if (p->x < 1 || p->x > WIDTH - 1)
        fx = -fx;
    fy = -gravity;
    if (p->y < 1 || p->y > HEIGHT - 1)
        fy = -fy;

    p->vx += dt * (fx + old.vx);
    p->vy += dt * (fy + old.vy);
}

int main() {
    int i;
    for (i = 0; i < 10; i++) {
        particles[i].x = 40 + rand() % 35;
        particles[i].y = 40 + rand() % 35;
        particles[i].vx = (double)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (double)rand() / RAND_MAX * 2 - 1;
    }

    double dt = 0.01;
    int steps = 10000;

    for (int step = 0; step < steps; step++) {
        for (int i = 0; i < 10; i++)
            verlet(&particles[i], dt);

        for (int i = 0; i < 10; i++) {
            printf("%lf,%lf\n", particles[i].x, particles[i].y);
        }
    }

    return 0;
}