//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    float x, y, vx, vy;
} Particle;

int main() {
    Particle particles[100];
    int i;

    srand(time(NULL));

    for (i = 0; i < 100; i++) {
        particles[i].x = rand() % WORLD_SIZE - WORLD_SIZE / 2;
        particles[i].y = rand() % WORLD_SIZE - WORLD_SIZE / 2;
        particles[i].vx = (rand() % 2) - 1;
        particles[i].vy = (rand() % 2) - 1;
    }

    while (1) {
        for (i = 0; i < 100; i++) {
            particles[i].x += particles[i].vx;
            particles[i].y += particles[i].vy;

            if (particles[i].x > WORLD_SIZE - 1) {
                particles[i].x = WORLD_SIZE - 1;
                particles[i].vx = -particles[i].vx;
            } else if (particles[i].x < 0) {
                particles[i].x = 0;
                particles[i].vx = -particles[i].vx;
            }

            if (particles[i].y > WORLD_SIZE - 1) {
                particles[i].y = WORLD_SIZE - 1;
                particles[i].vy = -particles[i].vy;
            } else if (particles[i].y < 0) {
                particles[i].y = 0;
                particles[i].vy = -particles[i].vy;
            }
        }

        for (i = 0; i < 100; i++) {
            printf("Particle %d: (%.2f, %.2f) vx: %f vy: %f\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
        }

        sleep(1);
    }

    return 0;
}