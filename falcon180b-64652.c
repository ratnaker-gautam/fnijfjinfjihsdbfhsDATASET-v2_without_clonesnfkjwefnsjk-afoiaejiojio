//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 10
#define dt 0.01
#define g 9.81
#define pi 3.14159265358979323846
#define L 1.0
#define M 0.1
#define k 0.01
#define r 0.05
#define omega 2.0 * pi * 10.0
#define t_end 1000.0

typedef struct {
    double x, y, vx, vy;
} Particle;

void init(Particle *p) {
    p->x = 0.0;
    p->y = 0.0;
    p->vx = 0.0;
    p->vy = 0.0;
}

void apply_force(Particle *p, double t) {
    p->vx += -k * p->x / M * t;
    p->vy += -g * t;
}

void update(Particle *p, double t) {
    p->x += p->vx * t;
    p->y += p->vy * t;
}

void oscillator(double t) {
    double x = r * cos(omega * t);
    double y = r * sin(omega * t);
    printf("Oscillator: (%.2f, %.2f)\n", x, y);
}

int main() {
    srand(time(NULL));
    Particle p[N];
    for (int i = 0; i < N; i++) {
        init(&p[i]);
        p[i].x = (double)rand() / RAND_MAX * L;
        p[i].y = 0.0;
    }

    for (int i = 0; i < N; i++) {
        printf("Particle %d: (%.2f, %.2f)\n", i + 1, p[i].x, p[i].y);
    }

    double t = 0.0;
    while (t < t_end) {
        for (int i = 0; i < N; i++) {
            apply_force(&p[i], dt);
            update(&p[i], dt);
        }
        oscillator(t);
        t += dt;
    }

    return 0;
}