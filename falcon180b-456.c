//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_PARTICLES 1000
#define WIDTH 800
#define HEIGHT 600

struct vector {
    double x;
    double y;
};

struct particle {
    struct vector position;
    struct vector velocity;
    double mass;
};

void init_particles(struct particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; ++i) {
        particles[i].position.x = rand() % WIDTH;
        particles[i].position.y = rand() % HEIGHT;
        particles[i].velocity.x = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].velocity.y = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].mass = 1.0;
    }
}

void draw_particle(struct particle p, int color) {
    int x = p.position.x;
    int y = p.position.y;

    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= WIDTH) x = WIDTH - 1;
    if (y >= HEIGHT) y = HEIGHT - 1;

    printf("%d,%d ", x, y);
}

void update_particles(struct particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; ++i) {
        particles[i].position.x += particles[i].velocity.x;
        particles[i].position.y += particles[i].velocity.y;

        if (particles[i].position.x < 0) {
            particles[i].position.x = WIDTH - 1;
            particles[i].velocity.x = -particles[i].velocity.x;
        } else if (particles[i].position.x >= WIDTH) {
            particles[i].position.x = 0;
            particles[i].velocity.x = -particles[i].velocity.x;
        }

        if (particles[i].position.y < 0) {
            particles[i].position.y = HEIGHT - 1;
            particles[i].velocity.y = -particles[i].velocity.y;
        } else if (particles[i].position.y >= HEIGHT) {
            particles[i].position.y = 0;
            particles[i].velocity.y = -particles[i].velocity.y;
        }
    }
}

int main() {
    struct particle particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        update_particles(particles);
        for (int i = 0; i < NUM_PARTICLES; ++i) {
            draw_particle(particles[i], rand() % 256);
        }
        printf("\n");
    }

    return 0;
}