//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_PARTICLES 1000
#define BOX_SIZE 200
#define GRAVITY 9.81
#define DAMPING 0.5
#define TIME_STEP 0.01

typedef struct particle {
    double x, y, vx, vy;
} particle;

void init_particles(particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].vx = (rand() % 101) - 50;
        particles[i].vy = (rand() % 101) - 50;
    }
}

void draw_particles(particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("*");
        printf("%.0f %.0f\n", particles[i].x, particles[i].y);
    }
}

void update_particles(particle* particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].vx += GRAVITY * dt;
        particles[i].vy += GRAVITY * dt;
        particles[i].vx -= particles[i].vx * DAMPING * dt;
        particles[i].vy -= particles[i].vy * DAMPING * dt;
        if (particles[i].x < 0) {
            particles[i].x = BOX_SIZE - 1;
        } else if (particles[i].x > BOX_SIZE - 1) {
            particles[i].x = 0;
        }
        if (particles[i].y < 0) {
            particles[i].y = BOX_SIZE - 1;
        } else if (particles[i].y > BOX_SIZE - 1) {
            particles[i].y = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    particle particles[NUM_PARTICLES];
    init_particles(particles);
    draw_particles(particles);
    for (int i = 0; i < 100; i++) {
        update_particles(particles, TIME_STEP);
        draw_particles(particles);
    }
    return 0;
}