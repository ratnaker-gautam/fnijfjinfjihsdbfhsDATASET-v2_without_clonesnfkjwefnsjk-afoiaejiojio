//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WALL_HEIGHT 5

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
        particles[i].x = (float)rand() / RAND_MAX * 10 - 5;
        particles[i].y = (float)rand() / RAND_MAX * 10 - 5;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
        num_particles++;
    }
}

void update() {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        if (particles[i].x < 0 || particles[i].x > 10) {
            particles[i].vx = -particles[i].vx;
        }
        if (particles[i].y < 0 || particles[i].y > 10) {
            particles[i].vy = -particles[i].vy;
        }
        if (particles[i].y >= WALL_HEIGHT) {
            particles[i].vy = -particles[i].vy;
        }
    }
}

void draw() {
    for (int i = 0; i < num_particles; i++) {
        printf("%.2f %.2f %.2f %.2f\n", particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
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