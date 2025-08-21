//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

typedef struct {
    int x;
    int y;
    int mass;
} Particle;

Particle particles[WORLD_SIZE][WORLD_SIZE];

void init() {
    int i, j;

    for (i = 0; i < WORLD_SIZE; i++) {
        for (j = 0; j < WORLD_SIZE; j++) {
            particles[i][j].x = i * 10;
            particles[i][j].y = j * 10;
            particles[i][j].mass = rand() % 10 + 1;
        }
    }
}

void update() {
    int i, j;

    for (i = 0; i < WORLD_SIZE; i++) {
        for (j = 0; j < WORLD_SIZE; j++) {
            particles[i][j].x += particles[i][j].mass * GRAVITY;
            particles[i][j].y += particles[i][j].mass * GRAVITY;

            if (particles[i][j].x < 0 || particles[i][j].x >= WORLD_SIZE ||
                    particles[i][j].y < 0 || particles[i][j].y >= WORLD_SIZE) {
                particles[i][j].x = rand() % WORLD_SIZE * 10;
                particles[i][j].y = rand() % WORLD_SIZE * 10;
            }
        }
    }
}

void draw() {
    int i, j;

    for (i = 0; i < WORLD_SIZE; i++) {
        for (j = 0; j < WORLD_SIZE; j++) {
            printf("(%d, %d) mass: %d\n", particles[i][j].x, particles[i][j].y, particles[i][j].mass);
        }
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        update();
        draw();
    }

    return 0;
}