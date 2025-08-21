//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define G 6.674e-11
#define DAMPING_COEFFICIENT 0.1
#define TIME_STEP 0.01

struct particle {
    double x;
    double y;
    double vx;
    double vy;
};

void init_particles(struct particle *particles) {
    srand(time(NULL));
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % 800 - 400;
        particles[i].y = rand() % 600 - 300;
        particles[i].vx = (rand() % 20 - 10) * 0.1;
        particles[i].vy = (rand() % 20 - 10) * 0.1;
    }
}

void update_particles(struct particle *particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;

        double dx = particles[i].x - 400;
        double dy = particles[i].y - 300;
        double r = sqrt(dx*dx + dy*dy);
        double f = G * 1000 / (r*r);
        particles[i].vx += dx * f * dt;
        particles[i].vy += dy * f * dt;

        particles[i].vx *= DAMPING_COEFFICIENT;
        particles[i].vy *= DAMPING_COEFFICIENT;
    }
}

void draw_particles(struct particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        int x = particles[i].x + 400;
        int y = particles[i].y + 300;
        printf("*");
    }
    printf("\n");
}

int main() {
    struct particle particles[NUM_PARTICLES];
    init_particles(particles);

    int num_steps = 100;
    for (int i = 0; i < num_steps; i++) {
        update_particles(particles, TIME_STEP);
        draw_particles(particles);
    }

    return 0;
}