//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_WIDTH 1000
#define WORLD_HEIGHT 1000

typedef struct {
    int x;
    int y;
    int velX;
    int velY;
} Particle;

Particle particles[100];
int numParticles = 0;

void initParticles() {
    for (int i = 0; i < 100; i++) {
        particles[i].x = rand() % WORLD_WIDTH;
        particles[i].y = rand() % WORLD_HEIGHT;
        particles[i].velX = rand() % 2 - 1;
        particles[i].velY = rand() % 2 - 1;
        numParticles++;
    }
}

void updateParticles() {
    for (int i = 0; i < numParticles; i++) {
        int newX = particles[i].x + particles[i].velX;
        int newY = particles[i].y + particles[i].velY;

        if (newX >= 0 && newX < WORLD_WIDTH && newY >= 0 && newY < WORLD_HEIGHT) {
            particles[i].x = newX;
            particles[i].y = newY;
        } else {
            particles[i].velX = -particles[i].velX;
            particles[i].velY = -particles[i].velY;
        }
    }
}

void drawParticles() {
    for (int i = 0; i < numParticles; i++) {
        printf("(%d, %d) ", particles[i].x, particles[i].y);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initParticles();

    while (1) {
        updateParticles();
        drawParticles();
        printf("Surprise! There's a particle at (%d, %d)\n", particles[0].x, particles[0].y);
    }

    return 0;
}