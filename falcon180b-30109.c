//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PARTICLES 100
#define BOX_SIZE 100

struct particle {
    double x, y, vx, vy;
};

void init_particles(struct particle* particles) {
    srand(time(NULL));
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vy = (double)rand() / RAND_MAX * 10 - 5;
    }
}

void update_particles(struct particle* particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;

        if (particles[i].x < 0) {
            particles[i].x = BOX_SIZE;
        } else if (particles[i].x > BOX_SIZE) {
            particles[i].x = 0;
        }

        if (particles[i].y < 0) {
            particles[i].y = BOX_SIZE;
        } else if (particles[i].y > BOX_SIZE) {
            particles[i].y = 0;
        }
    }
}

void print_particles(struct particle* particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("(%d,%d)\n", particles[i].x, particles[i].y);
    }
}

int main() {
    struct particle particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        update_particles(particles, 0.1);
        print_particles(particles);
        system("clear");
    }

    return 0;
}