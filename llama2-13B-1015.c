//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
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

void initParticles(void) {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x = (float)rand() / RAND_MAX * WORLD_SIZE;
        particles[i].y = (float)rand() / RAND_MAX * WORLD_SIZE;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
    }
}

void updateParticles(void) {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vx += GRAVITY;
        particles[i].vy += GRAVITY;
        if (particles[i].x < 0 || particles[i].x >= WORLD_SIZE ||
                particles[i].y < 0 || particles[i].y >= WORLD_SIZE) {
            particles[i].vx = -particles[i].vx;
            particles[i].vy = -particles[i].vy;
        }
    }
}

void drawParticles(void) {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        printf("(%.2f, %.2f) ", particles[i].x, particles[i].y);
    }
    printf("\n");
}

int main(void) {
    srand(time(NULL));
    initParticles();
    for (int i = 0; i < 1000; i++) {
        updateParticles();
        drawParticles();
    }
    return 0;
}