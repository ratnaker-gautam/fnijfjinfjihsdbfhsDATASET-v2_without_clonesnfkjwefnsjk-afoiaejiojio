//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    int x;
    int y;
    int velocityX;
    int velocityY;
} Particle;

Particle particles[WORLD_SIZE][WORLD_SIZE];

void initParticles(void) {
    int i, j;
    for (i = 0; i < WORLD_SIZE; i++) {
        for (j = 0; j < WORLD_SIZE; j++) {
            particles[i][j].x = i * 10;
            particles[i][j].y = j * 10;
            particles[i][j].velocityX = (rand() % 2) ? 1 : -1;
            particles[i][j].velocityY = (rand() % 2) ? 1 : -1;
        }
    }
}

void updateParticles(void) {
    int i, j;
    for (i = 0; i < WORLD_SIZE; i++) {
        for (j = 0; j < WORLD_SIZE; j++) {
            particles[i][j].x += particles[i][j].velocityX;
            particles[i][j].y += particles[i][j].velocityY;
            if (particles[i][j].x >= WORLD_SIZE || particles[i][j].x < 0) {
                particles[i][j].velocityX = -particles[i][j].velocityX;
            }
            if (particles[i][j].y >= WORLD_SIZE || particles[i][j].y < 0) {
                particles[i][j].velocityY = -particles[i][j].velocityY;
            }
        }
    }
}

void drawParticles(void) {
    int i, j;
    for (i = 0; i < WORLD_SIZE; i++) {
        for (j = 0; j < WORLD_SIZE; j++) {
            printf("(%d, %d) ", particles[i][j].x, particles[i][j].y);
        }
        printf("\n");
    }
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