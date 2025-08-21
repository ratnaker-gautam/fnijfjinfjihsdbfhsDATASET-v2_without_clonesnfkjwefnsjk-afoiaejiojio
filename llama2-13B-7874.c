//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.81
#define TIME_STEP 0.01
#define WORLD_SIZE 10

typedef struct {
    double x, y, vx, vy;
} Particle;

Particle particles[WORLD_SIZE];

void init_particles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].x = (double)i / WORLD_SIZE * 10 - 5;
        particles[i].y = (double)i / WORLD_SIZE * 10 - 5;
        particles[i].vx = 0;
        particles[i].vy = 0;
    }
}

void update_particles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        particles[i].vx += GRAVITY * particles[i].y;
        particles[i].vy += GRAVITY * particles[i].x;
        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;
        if (particles[i].x < 0 || particles[i].x > 10 ||
                particles[i].y < 0 || particles[i].y > 10) {
            particles[i].vx = 0;
            particles[i].vy = 0;
        }
    }
}

void draw_particles() {
    int i;
    for (i = 0; i < WORLD_SIZE; i++) {
        printf("(%.2f,%.2f) ", particles[i].x, particles[i].y);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init_particles();
    for (int i = 0; i < 1000; i++) {
        update_particles();
        draw_particles();
    }
    return 0;
}