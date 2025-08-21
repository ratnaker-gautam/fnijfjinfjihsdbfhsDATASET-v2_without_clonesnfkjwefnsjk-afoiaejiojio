//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

Particle particles[100];

void initParticles() {
    int i;
    for (i = 0; i < 100; i++) {
        particles[i].x = (float)rand() / RAND_MAX * WIDTH;
        particles[i].y = (float)rand() / RAND_MAX * HEIGHT;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
    }
}

void updateParticles() {
    int i;
    for (i = 0; i < 100; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        if (particles[i].x < 0) {
            particles[i].x = 0;
            particles[i].vx = -particles[i].vx;
        } else if (particles[i].x > WIDTH) {
            particles[i].x = WIDTH;
            particles[i].vx = -particles[i].vx;
        }
        if (particles[i].y < 0) {
            particles[i].y = 0;
            particles[i].vy = -particles[i].vy;
        } else if (particles[i].y > HEIGHT) {
            particles[i].y = HEIGHT;
            particles[i].vy = -particles[i].vy;
        }
    }
}

void drawParticles() {
    int i;
    for (i = 0; i < 100; i++) {
        printf("(%f, %f) ", particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(NULL));
    initParticles();
    updateParticles();
    drawParticles();
    return 0;
}