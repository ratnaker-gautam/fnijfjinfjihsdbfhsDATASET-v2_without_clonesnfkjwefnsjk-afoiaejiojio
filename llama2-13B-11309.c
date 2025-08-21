//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WALL_MAGIC 100

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

Particle particles[10];
int numParticles = 0;

void initParticles() {
    for (int i = 0; i < 10; i++) {
        particles[i].x = (float)rand() / RAND_MAX * 10 - 5;
        particles[i].y = (float)rand() / RAND_MAX * 10 - 5;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
        numParticles++;
    }
}

void updateParticles() {
    for (int i = 0; i < numParticles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        if (particles[i].x < 0) {
            particles[i].x = 0;
            particles[i].vx = -particles[i].vx;
        } else if (particles[i].x > 10) {
            particles[i].x = 10;
            particles[i].vx = -particles[i].vx;
        }
        if (particles[i].y < 0) {
            particles[i].y = 0;
            particles[i].vy = -particles[i].vy;
        } else if (particles[i].y > 10) {
            particles[i].y = 10;
            particles[i].vy = -particles[i].vy;
        }
        particles[i].vx += GRAVITY;
        particles[i].vy += GRAVITY;
    }
}

void drawParticles() {
    for (int i = 0; i < numParticles; i++) {
        printf("%.2f %.2f\n", particles[i].x, particles[i].y);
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