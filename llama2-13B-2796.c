//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    float x, y, vx, vy;
} Particle;

Particle particles[WORLD_SIZE];

void initParticles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x = (float)i * 2 - WORLD_SIZE;
        particles[i].y = (float)i * 2 - WORLD_SIZE;
        particles[i].vx = (float)(i % 2 == 0 ? 1 : -1);
        particles[i].vy = (float)(i % 2 == 0 ? 1 : -1);
    }
}

void updateParticles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vy += GRAVITY;
        if (particles[i].y < 0) {
            particles[i].vy = -particles[i].vy;
            particles[i].y = 0;
        }
        particles[i].vx += (particles[i].vy > 0 ? 1 : -1) * 0.1;
    }
}

void renderParticles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        printf("Particle %d: (%.2f, %.2f) vx: %f vy: %f\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(NULL));
    initParticles();
    updateParticles();
    renderParticles();
    updateParticles();
    renderParticles();
    return 0;
}