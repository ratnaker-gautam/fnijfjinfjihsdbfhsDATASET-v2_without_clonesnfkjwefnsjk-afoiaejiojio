//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 10000
#define TIME_STEP 0.001
#define SIGMA 0.01

typedef struct {
    double x, y, dx, dy;
} Particle;

void init_particles(Particle *particles) {
    for (int i = 0; i < N; ++i) {
        particles[i].x = rand() % 100;
        particles[i].y = rand() % 100;
        particles[i].dx = 0;
        particles[i].dy = 0;
    }
}

void drift(Particle *particles, double dt) {
    for (int i = 0; i < N; ++i) {
        particles[i].dx += SIGMA * particles[i].dy;
        particles[i].dy -= SIGMA * particles[i].dx;
        particles[i].x += particles[i].dx * dt;
        particles[i].y += particles[i].dy * dt;
    }
}

void metropolis_hastings(Particle *particles, int steps) {
    for (int step = 0; step < steps; ++step) {
        for (int i = 0; i < N; ++i) {
            double x0 = particles[i].x;
            double y0 = particles[i].y;

            double dx = 2 * SIGMA * rand() / RAND_MAX - SIGMA;
            double dy = 2 * SIGMA * rand() / RAND_MAX - SIGMA;

            double dx_sq = dx * dx;
            double dy_sq = dy * dy;
            double dE = dx_sq + dy_sq - (2 * SIGMA * SIGMA);

            if (dE < 0) {
                particles[i].dx = dx;
                particles[i].dy = dy;
            } else {
                double r = rand() / (double)RAND_MAX;
                if (r < exp(-dE / (double)N)) {
                    particles[i].dx = dx;
                    particles[i].dy = dy;
                }
            }

            double x1 = x0 + dx * TIME_STEP;
            double y1 = y0 + dy * TIME_STEP;

            if (x1 < 0 || x1 > 100 || y1 < 0 || y1 > 100) {
                particles[i].dx = 0;
                particles[i].dy = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Particle particles[N];
    init_particles(particles);

    int steps = 1000;
    for (int i = 0; i < 5; ++i) {
        drift(particles, TIME_STEP);
        metropolis_hastings(particles, steps);
    }

    for (int i = 0; i < N; ++i) {
        printf("(%d, %d)\n", (int)particles[i].x, (int)particles[i].y);
    }

    return 0;
}