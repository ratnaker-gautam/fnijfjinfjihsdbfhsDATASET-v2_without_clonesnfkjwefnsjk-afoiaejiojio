//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WIDTH 1000
#define HEIGHT 800

typedef struct {
    int x;
    int y;
} Particle;

Particle particles[100];

void init() {
    int i;
    for (i = 0; i < 100; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
    }
}

void update() {
    int i;
    for (i = 0; i < 100; i++) {
        particles[i].x += (rand() % 2) - WIDTH / 2;
        particles[i].y += (rand() % 2) - HEIGHT / 2;
        particles[i].x *= 0.95;
        particles[i].y *= 0.95;
        if (particles[i].x < 0 || particles[i].x >= WIDTH ||
                particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].x = rand() % WIDTH;
            particles[i].y = rand() % HEIGHT;
        }
    }
}

void draw() {
    int i;
    for (i = 0; i < 100; i++) {
        printf("[%d] (%d, %d)\n", i, particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(NULL));
    init();
    update();
    draw();
    update();
    draw();
    // ... repeat! 😄
    return 0;
}