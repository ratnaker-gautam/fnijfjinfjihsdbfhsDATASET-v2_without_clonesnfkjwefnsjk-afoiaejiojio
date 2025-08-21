//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8
#define WORLD_WIDTH 800
#define WORLD_HEIGHT 600

typedef struct {
    float x, y, vx, vy;
} Particle;

void initParticles(int numParticles) {
    Particle particles[numParticles];
    for (int i = 0; i < numParticles; i++) {
        particles[i].x = (float)rand() / RAND_MAX * WORLD_WIDTH;
        particles[i].y = (float)rand() / RAND_MAX * WORLD_HEIGHT;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
    }
}

void updateParticles(Particle particles[], int numParticles) {
    for (int i = 0; i < numParticles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vx += GRAVITY;
        particles[i].vy += GRAVITY;
        if (particles[i].x < 0 || particles[i].x > WORLD_WIDTH) {
            particles[i].vx = -particles[i].vx;
        }
        if (particles[i].y < 0 || particles[i].y > WORLD_HEIGHT) {
            particles[i].vy = -particles[i].vy;
        }
    }
}

void drawParticles(Particle particles[], int numParticles) {
    for (int i = 0; i < numParticles; i++) {
        printf("%.2f,%.2f\n", particles[i].x, particles[i].y);
    }
}

int main() {
    int numParticles = 100;
    Particle particles[numParticles];
    initParticles(numParticles);

    for (int i = 0; i < 1000; i++) {
        updateParticles(particles, numParticles);
        drawParticles(particles, numParticles);
    }

    return 0;
}