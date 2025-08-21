//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

int main() {
    int num_particles = 100;
    Particle particles[num_particles];

    for (int i = 0; i < num_particles; i++) {
        particles[i].x = (float)rand() / RAND_MAX * WORLD_SIZE;
        particles[i].y = (float)rand() / RAND_MAX * WORLD_SIZE;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
    }

    while (1) {
        for (int i = 0; i < num_particles; i++) {
            particles[i].x += particles[i].vx;
            particles[i].y += particles[i].vy;

            if (particles[i].x < 0 || particles[i].x >= WORLD_SIZE ||
                particles[i].y < 0 || particles[i].y >= WORLD_SIZE) {
                particles[i].vx = -particles[i].vx;
                particles[i].vy = -particles[i].vy;
            }

            if (particles[i].vx == 0 && particles[i].vy == 0) {
                particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
                particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
            }
        }

        for (int i = 0; i < num_particles; i++) {
            printf("Particle %d: x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
        }

        usleep(1000);
    }

    return 0;
}