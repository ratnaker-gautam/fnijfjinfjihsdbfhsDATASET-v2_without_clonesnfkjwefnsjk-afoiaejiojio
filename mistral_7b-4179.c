//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define NUM_PARTICLES 100
#define BOX_SIZE 10.0
#define TIME_STEP 0.01
#define MIN_DISTANCE 0.1

typedef struct {
    double x, y, vx, vy;
} Particle;

void init_particles(Particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % (int)(BOX_SIZE / MIN_DISTANCE) * MIN_DISTANCE;
        particles[i].y = rand() % (int)(BOX_SIZE / MIN_DISTANCE) * MIN_DISTANCE;
        particles[i].vx = (double)rand() / RAND_MAX * 2 * PI - PI;
        particles[i].vy = (double)rand() / RAND_MAX * 2 * PI - PI;
    }
}

void print_particles(Particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: (%lf, %lf) (%lf, %lf)\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

void update_particles(Particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        double x = particles[i].x;
        double y = particles[i].y;
        double vx = particles[i].vx;
        double vy = particles[i].vy;

        for (int j = 0; j < NUM_PARTICLES; j++) {
            if (&particles[i] != &particles[j]) {
                double dx = fabs(particles[j].x - x);
                double dy = fabs(particles[j].y - y);

                if (dx < MIN_DISTANCE + vx * TIME_STEP && dy < MIN_DISTANCE + vy * TIME_STEP) {
                    double d = sqrt(dx * dx + dy * dy);
                    double force_x = (particles[j].x - x) / d;
                    double force_y = (particles[j].y - y) / d;
                    double mag = sqrt(force_x * force_x + force_y * force_y);

                    force_x *= 10.0;
                    force_y *= 10.0;

                    vx += force_x;
                    vy += force_y;
                }
            }
        }

        particles[i].x += vx * TIME_STEP;
        particles[i].y += vy * TIME_STEP;
    }
}

int main() {
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];

    init_particles(particles);

    int steps = 1000;

    for (int i = 0; i < steps; i++) {
        update_particles(particles);

        if (i % 100 == 0) {
            printf("Step %d:\n", i);
            print_particles(particles);
        }
    }

    print_particles(particles);

    return 0;
}