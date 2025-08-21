//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef struct {
    int x;
    int y;
    int velocityX;
    int velocityY;
} Particle;

Particle particles[100];
int numParticles = 0;

void initParticles() {
    int i;
    for (i = 0; i < 100; i++) {
        particles[i].x = (rand() % WINDOW_WIDTH) - WINDOW_WIDTH / 2;
        particles[i].y = (rand() % WINDOW_HEIGHT) - WINDOW_HEIGHT / 2;
        particles[i].velocityX = (rand() % 5) - 2.5;
        particles[i].velocityY = (rand() % 5) - 2.5;
        numParticles++;
    }
}

void updateParticles() {
    int i;
    for (i = 0; i < numParticles; i++) {
        particles[i].x += particles[i].velocityX;
        particles[i].y += particles[i].velocityY;
        particles[i].velocityX += GRAVITY;
        particles[i].velocityY += GRAVITY;
        if (particles[i].x < 0 || particles[i].x >= WINDOW_WIDTH) {
            particles[i].velocityX = -particles[i].velocityX;
        }
        if (particles[i].y < 0 || particles[i].y >= WINDOW_HEIGHT) {
            particles[i].velocityY = -particles[i].velocityY;
        }
    }
}

void drawParticles() {
    int i;
    for (i = 0; i < numParticles; i++) {
        printf("%d %d %d %d\n", particles[i].x, particles[i].y, particles[i].velocityX, particles[i].velocityY);
    }
}

int main() {
    srand(time(NULL));
    initParticles();
    updateParticles();
    drawParticles();
    return 0;
}