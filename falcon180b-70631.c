//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PARTICLES 1000
#define PI 3.14159265358979323846

struct particle {
    double x;
    double y;
    double vx;
    double vy;
    double mass;
};

void init_particles(struct particle *particles, int num_particles) {
    int i;
    for (i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 800 - 400;
        particles[i].y = rand() % 600 - 300;
        particles[i].vx = (rand() % 10 - 5) / 10.0;
        particles[i].vy = (rand() % 10 - 5) / 10.0;
        particles[i].mass = rand() % 10 + 1;
    }
}

void update_particles(struct particle *particles, int num_particles, double dt) {
    int i;
    for (i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
    }
}

void draw_particles(struct particle *particles, int num_particles) {
    int i;
    for (i = 0; i < num_particles; i++) {
        printf("%.2f, %.2f\n", particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(NULL));

    struct particle particles[MAX_PARTICLES];
    int num_particles = rand() % MAX_PARTICLES + 1;

    init_particles(particles, num_particles);

    double dt = 0.01;
    int steps = 100;

    int i;
    for (i = 0; i < steps; i++) {
        update_particles(particles, num_particles, dt);
        draw_particles(particles, num_particles);
    }

    return 0;
}