//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 100

typedef struct {
    int x;
    int y;
    int vx;
    int vy;
} Particle;

Particle particles[N];

void init() {
    int i;
    for (i = 0; i < N; i++) {
        particles[i].x = i % 100;
        particles[i].y = i / 100;
        particles[i].vx = (i % 2) ? 1 : -1;
        particles[i].vy = (i % 2) ? -1 : 1;
    }
}

void update() {
    int i;
    for (i = 0; i < N; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].vx += (particles[i].vx > 0.1) ? -0.1 : 0.1;
        particles[i].vy += (particles[i].vy > 0.1) ? -0.1 : 0.1;
    }
}

void draw() {
    int i;
    for (i = 0; i < N; i++) {
        printf("[%d, %d]", particles[i].x, particles[i].y);
    }
    printf("\n");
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