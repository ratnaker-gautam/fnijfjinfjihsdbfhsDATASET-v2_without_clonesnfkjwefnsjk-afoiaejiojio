//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Donald Knuth
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double m;
    double x;
    double y;
    double vx;
    double vy;
} Particle;

void initialize(Particle *p, double m, double x, double y, double vx, double vy) {
    p->m = m;
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

void update(Particle *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

void draw(const Particle *p) {
    printf("(%f, %f)\n", p->x, p->y);
}

int main() {
    const double dt = 0.01;
    const int num_particles = 10;
    Particle particles[num_particles];

    // Initialize particles
    for (int i = 0; i < num_particles; i++) {
        double m = 1.0 + (double)rand() / RAND_MAX;
        double x = (double)rand() / RAND_MAX;
        double y = (double)rand() / RAND_MAX;
        double vx = 0.0;
        double vy = 0.0;
        initialize(&particles[i], m, x, y, vx, vy);
    }

    // Simulate and draw particles
    for (double t = 0.0; t < 10.0; t += dt) {
        // Update particle positions
        for (int i = 0; i < num_particles; i++) {
            update(&particles[i], dt);
        }

        // Draw particles
        for (int i = 0; i < num_particles; i++) {
            draw(&particles[i]);
        }

        printf("\n");
    }

    return 0;
}