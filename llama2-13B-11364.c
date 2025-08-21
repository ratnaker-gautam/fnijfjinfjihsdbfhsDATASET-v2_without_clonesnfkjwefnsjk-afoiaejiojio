//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 10

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

Particle particles[WORLD_SIZE];

void initParticles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x = (float)i / 10.0;
        particles[i].y = (float)(i % 2) * 2 - 1;
        particles[i].vx = 0.1 * (float)(i % 2) - 0.05;
        particles[i].vy = 0.1 * (float)(i / 2) + 0.05;
    }
}

void updateParticles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vx += GRAVITY * particles[i].y;
        particles[i].vy += GRAVITY * particles[i].x;
    }
}

void drawParticles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        printf("Particle %d: (%.2f, %.2f) vx: %.2f vy: %.2f\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(NULL));
    initParticles();
    for (int i = 0; i < 1000; i++) {
        updateParticles();
        drawParticles();
    }
    return 0;
}