//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define GRAVITY 9.8
#define WORLD_SIZE 10

typedef struct {
    float x, y, vx, vy;
} Particle;

void initParticles(int numParticles) {
    Particle particles[numParticles];
    for (int i = 0; i < numParticles; i++) {
        particles[i].x = (float)(i % WORLD_SIZE) * 2 - WORLD_SIZE;
        particles[i].y = (float)(i / WORLD_SIZE) * 2 - WORLD_SIZE;
        particles[i].vx = (float)(rand() % 2) - 1;
        particles[i].vy = (float)(rand() % 2) - 1;
    }
}

void updateParticles(Particle *particles, int numParticles) {
    for (int i = 0; i < numParticles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vx += GRAVITY * particles[i].y;
        particles[i].vy += GRAVITY * particles[i].x;
    }
}

void renderParticles(Particle *particles, int numParticles) {
    for (int i = 0; i < numParticles; i++) {
        printf("Particle %d: (%.2f, %.2f) vx: %.2f vy: %.2f\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(NULL));
    int numParticles = 100;
    Particle particles[numParticles];

    initParticles(numParticles);

    for (int i = 0; i < 1000; i++) {
        updateParticles(particles, numParticles);
        renderParticles(particles, numParticles);
    }

    return 0;
}