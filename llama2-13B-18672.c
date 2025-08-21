//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

struct particle {
    double x;
    double y;
    double vx;
    double vy;
};

struct planet {
    double x;
    double y;
    double mass;
};

void simulate(struct particle *particles, int num_particles, struct planet *planets, int num_planets) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].vx += GRAVITY * (particles[i].x - planets[i % num_planets].x) / (particles[i].x - planets[i % num_planets].x);
        particles[i].vy += GRAVITY * (particles[i].y - planets[i % num_planets].y) / (particles[i].y - planets[i % num_planets].y);
    }
}

int main() {
    srand(time(NULL));

    struct particle particles[10];
    for (int i = 0; i < 10; i++) {
        particles[i].x = rand() % WORLD_SIZE;
        particles[i].y = rand() % WORLD_SIZE;
        particles[i].vx = (double)rand() / RAND_MAX;
        particles[i].vy = (double)rand() / RAND_MAX;
    }

    struct planet planets[5];
    for (int i = 0; i < 5; i++) {
        planets[i].x = WORLD_SIZE / 2 + (double)rand() / RAND_MAX * WORLD_SIZE;
        planets[i].y = WORLD_SIZE / 2 + (double)rand() / RAND_MAX * WORLD_SIZE;
        planets[i].mass = (double)rand() / RAND_MAX;
    }

    simulate(particles, 10, planets, 5);

    for (int i = 0; i < 10; i++) {
        printf("Particle %d: x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }

    return 0;
}