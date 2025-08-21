//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    float x, y, vx, vy; // position and velocity
} Particle;

void initParticles(int numParticles) {
    Particle particles[numParticles];
    for (int i = 0; i < numParticles; i++) {
        particles[i].x = (float)rand() / RAND_MAX * WIDTH;
        particles[i].y = (float)rand() / RAND_MAX * HEIGHT;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
    }
}

void updateParticles(Particle *particles, int numParticles) {
    for (int i = 0; i < numParticles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vx += (particles[i].vx < 0 ? 2 : -2);
        particles[i].vy += (particles[i].vy < 0 ? 2 : -2);
    }
}

void drawParticles(Particle *particles, int numParticles) {
    for (int i = 0; i < numParticles; i++) {
        float x = particles[i].x;
        float y = particles[i].y;
        printf("Particle %d: (%.2f, %.2f)\n", i, x, y);
        if (x >= WIDTH || x < 0 || y >= HEIGHT || y < 0) {
            particles[i].vx = -particles[i].vx;
            particles[i].vy = -particles[i].vy;
        }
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