//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_PARTICLES 1000
#define GRAVITY 9.8
#define RESTITUTION 0.5

typedef struct {
    int x, y;
    int vx, vy;
} Particle;

void init_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = HEIGHT - 1;
        particles[i].vx = (rand() % 3) - 1;
        particles[i].vy = -1;
    }
}

void draw_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("*");
    }
    printf("\n");
}

void update_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        if (particles[i].y < 0) {
            particles[i].y = HEIGHT - 1;
            particles[i].vy = -particles[i].vy;
        }

        for (int j = 0; j < num_particles; j++) {
            if (i!= j && particles[i].x < particles[j].x + WIDTH && particles[i].x + WIDTH > particles[j].x) {
                particles[i].vx = -particles[i].vx;
            }
        }
    }
}

void main() {
    srand(time(NULL));
    Particle particles[MAX_PARTICLES];
    int num_particles = rand() % MAX_PARTICLES + 1;

    init_particles(particles, num_particles);

    while (1) {
        draw_particles(particles, num_particles);
        update_particles(particles, num_particles);
    }
}