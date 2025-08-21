//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PARTICLES 1000

struct Particle {
    double x, y;
    double vx, vy;
};

double rand_double(double min, double max) {
    return (double)rand() / RAND_MAX * (max - min) + min;
}

void init_particles(struct Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand_double(0, WIDTH);
        particles[i].y = rand_double(0, HEIGHT);
        particles[i].vx = rand_double(-5.0, 5.0);
        particles[i].vy = rand_double(-5.0, 5.0);
    }
}

void simulate(struct Particle *particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;

        if (particles[i].x < 0) {
            particles[i].x = WIDTH;
        } else if (particles[i].x > WIDTH) {
            particles[i].x = 0;
        }

        if (particles[i].y < 0) {
            particles[i].y = HEIGHT;
        } else if (particles[i].y > HEIGHT) {
            particles[i].y = 0;
        }
    }
}

void draw_particles(struct Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        int x = (int)particles[i].x;
        int y = (int)particles[i].y;
        printf("*");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    struct Particle particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        simulate(particles, 0.01);
        draw_particles(particles);
    }

    return 0;
}