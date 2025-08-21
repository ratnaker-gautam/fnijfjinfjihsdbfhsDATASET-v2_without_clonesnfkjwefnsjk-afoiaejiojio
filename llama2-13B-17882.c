//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_WIDTH 1000
#define WORLD_HEIGHT 1000

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

Particle particles[100];
int num_particles = 0;

void init_particles(void) {
    int i;
    for (i = 0; i < 100; i++) {
        particles[i].x = (float)rand() / RAND_MAX * WORLD_WIDTH;
        particles[i].y = (float)rand() / RAND_MAX * WORLD_HEIGHT;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
        num_particles++;
    }
}

void update_particles(void) {
    int i;
    for (i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        if (particles[i].x > WORLD_WIDTH) {
            particles[i].x = WORLD_WIDTH;
            particles[i].vx = -particles[i].vx;
        } else if (particles[i].x < 0) {
            particles[i].x = 0;
            particles[i].vx = -particles[i].vx;
        }
        if (particles[i].y > WORLD_HEIGHT) {
            particles[i].y = WORLD_HEIGHT;
            particles[i].vy = -particles[i].vy;
        } else if (particles[i].y < 0) {
            particles[i].y = 0;
            particles[i].vy = -particles[i].vy;
        }
        particles[i].vx += GRAVITY;
        particles[i].vy += GRAVITY;
    }
}

void draw_particles(void) {
    int i;
    for (i = 0; i < num_particles; i++) {
        printf("[%f, %f]", particles[i].x, particles[i].y);
    }
}

int main(void) {
    srand(time(NULL));
    init_particles();
    while (1) {
        update_particles();
        draw_particles();
        sleep(1);
    }
    return 0;
}