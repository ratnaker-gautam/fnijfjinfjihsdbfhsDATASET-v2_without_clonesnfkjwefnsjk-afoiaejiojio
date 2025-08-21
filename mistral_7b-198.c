//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100
#define G 9.81

typedef struct {
    double x, y, vx, vy;
} particle_t;

void init(particle_t *p, double x, double y, double vx, double vy) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

void update(particle_t *p, double dt) {
    double ax = p->vx;
    double ay = p->vy + 0.5 * G * dt;

    p->x += p->vx * dt + 0.5 * ax * pow(dt, 2);
    p->y += p->vy * dt + 0.5 * ay * pow(dt, 2);

    p->vx += ax * dt;
    p->vy += ay * dt;
}

int main() {
    particle_t balls[N];

    for (int i = 0; i < N; i++) {
        double x = (i % 2 == 0) ? 50 + i * 2 : 50 - i * 2;
        double y = 100;
        double vx = (i % 2 == 0) ? 1 : -1;
        double vy = 0;

        init(&balls[i], x, y, vx, vy);
    }

    const double dt = 0.01;

    for (int step = 0; step < 100000; step++) {
        for (int i = 0; i < N; i++) {
            update(&balls[i], dt);

            if (balls[i].y < 0) {
                balls[i].vy *= -1;
            }
        }
    }

    for (int i = 0; i < N; i++) {
        printf("Ball %d: (%lf, %lf)\n", i, balls[i].x, balls[i].y);
    }

    return 0;
}