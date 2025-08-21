//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8
#define WIDTH 800
#define HEIGHT 600

typedef struct {
    float x, y, vx, vy;
} Particle;

Particle particles[100];
int numParticles = 0;

void initParticles() {
    for (int i = 0; i < 100; i++) {
        particles[i].x = (float)rand() / RAND_MAX * WIDTH;
        particles[i].y = (float)rand() / RAND_MAX * HEIGHT;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
        numParticles++;
    }
}

void updateParticles() {
    for (int i = 0; i < numParticles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vx += GRAVITY;
        particles[i].vy += GRAVITY;
        if (particles[i].x < 0 || particles[i].x >= WIDTH ||
                particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].vx = -particles[i].vx;
            particles[i].vy = -particles[i].vy;
        }
    }
}

void drawParticles() {
    for (int i = 0; i < numParticles; i++) {
        printf(" %.2f,%.2f", particles[i].x, particles[i].y);
    }
}

int main() {
    initParticles();
    updateParticles();
    drawParticles();
    return 0;
}