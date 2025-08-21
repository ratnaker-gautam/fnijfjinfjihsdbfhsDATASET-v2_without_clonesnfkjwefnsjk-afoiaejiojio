//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PARTICLES 1000
#define GRAVITY 0.1
#define DAMPING 0.05

typedef struct {
    float x, y;
    float vx, vy;
} Particle;

void init_particles(Particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = (float)rand() / RAND_MAX;
        particles[i].y = (float)rand() / RAND_MAX;
        particles[i].vx = (float)rand() / RAND_MAX - 0.5;
        particles[i].vy = (float)rand() / RAND_MAX - 0.5;
    }
}

void update_particles(Particle* particles, float dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;

        particles[i].vx += GRAVITY * dt;
        particles[i].vy += GRAVITY * dt;

        particles[i].vx *= DAMPING;
        particles[i].vy *= DAMPING;
    }
}

void draw_particles(Particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("*");
        printf("%.2f, %.2f\n", particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    float dt = 0.1;

    while (1) {
        update_particles(particles, dt);
        draw_particles(particles);
        printf("\n");

        usleep(100000);
    }

    return 0;
}