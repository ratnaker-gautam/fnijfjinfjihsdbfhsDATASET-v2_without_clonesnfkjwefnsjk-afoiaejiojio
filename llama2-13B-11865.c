//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: innovative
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

Particle particles[WORLD_SIZE];

void init() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x = (float)rand() / RAND_MAX * WORLD_SIZE;
        particles[i].y = (float)rand() / RAND_MAX * WORLD_SIZE;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
    }
}

void update() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vx += GRAVITY * particles[i].y;
        particles[i].vy += GRAVITY * particles[i].x;
        if (particles[i].x < 0 || particles[i].x >= WORLD_SIZE ||
                particles[i].y < 0 || particles[i].y >= WORLD_SIZE) {
            particles[i].vx = -particles[i].vx;
            particles[i].vy = -particles[i].vy;
        }
    }
}

void draw() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        printf("Particle %d: (%f, %f) vx: %f vy: %f\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(NULL));
    init();
    update();
    draw();
    return 0;
}