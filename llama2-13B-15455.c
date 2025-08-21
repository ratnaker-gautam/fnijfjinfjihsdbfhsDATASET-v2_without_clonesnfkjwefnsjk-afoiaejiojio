//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    int x;
    int y;
    int mass;
} Particle;

Particle particles[WORLD_SIZE];

void initParticles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x = i * 20 - WORLD_SIZE * 10;
        particles[i].y = rand() % WORLD_SIZE - WORLD_SIZE * 10;
        particles[i].mass = rand() % 10 + 1;
    }
}

void updateParticles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x += particles[i].mass * GRAVITY * particles[i].y / 1000;
        particles[i].y += particles[i].mass * GRAVITY * particles[i].x / 1000;
    }
}

void drawParticles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        printf("Particle %d: x = %d, y = %d\n", i, particles[i].x, particles[i].y);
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