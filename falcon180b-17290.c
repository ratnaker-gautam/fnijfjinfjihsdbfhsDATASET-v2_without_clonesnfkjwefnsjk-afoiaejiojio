//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} particle;

void initialize_particles(particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 800;
        particles[i].y = rand() % 600;
        particles[i].vx = rand() % 10 - 5;
        particles[i].vy = rand() % 10 - 5;
    }
}

void update_particles(particle *particles, int num_particles, double dt) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
    }
}

void draw_particles(particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("%.2f, %.2f\n", particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(NULL));

    int num_particles = 100;
    particle particles[num_particles];

    initialize_particles(particles, num_particles);

    double dt = 0.01;
    int num_steps = 1000;

    for (int i = 0; i < num_steps; i++) {
        update_particles(particles, num_particles, dt);
        draw_particles(particles, num_particles);
    }

    return 0;
}