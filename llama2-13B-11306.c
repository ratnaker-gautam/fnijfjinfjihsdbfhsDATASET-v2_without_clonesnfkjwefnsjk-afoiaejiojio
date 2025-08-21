//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    int x;
    int y;
    int size;
    int speed;
} Particle;

Particle particles[100];

void initParticles() {
    int i;
    for (i = 0; i < 100; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].size = 5 + rand() % 10;
        particles[i].speed = 2 + rand() % 5;
    }
}

void updateParticles() {
    int i;
    for (i = 0; i < 100; i++) {
        particles[i].x += particles[i].speed;
        if (particles[i].x >= WIDTH) {
            particles[i].x = 0;
        }
        if (particles[i].y >= HEIGHT) {
            particles[i].y = 0;
        }
    }
}

void drawParticles() {
    int i;
    for (i = 0; i < 100; i++) {
        printf(".");
        if (particles[i].size > 0) {
            printf("|%d|", particles[i].size);
            particles[i].size--;
        }
    }
}

int main() {
    srand(time(NULL));
    initParticles();
    while (1) {
        updateParticles();
        drawParticles();
        printf("\n");
    }
    return 0;
}