//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: curious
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

Particle particles[100];
int num_particles = 0;

void init() {
    for (int i = 0; i < 100; i++) {
        particles[i].x = (float)rand() / RAND_MAX * WORLD_SIZE;
        particles[i].y = (float)rand() / RAND_MAX * WORLD_SIZE;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
        num_particles++;
    }
}

void update() {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vx += GRAVITY;
        particles[i].vy += GRAVITY;
        if (particles[i].x < 0 || particles[i].x >= WORLD_SIZE ||
                particles[i].y < 0 || particles[i].y >= WORLD_SIZE) {
            particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
            particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
        }
    }
}

void draw() {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f) velocity (%f, %f)\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(NULL));
    init();
    for (int i = 0; i < 1000; i++) {
        update();
        draw();
    }
    return 0;
}