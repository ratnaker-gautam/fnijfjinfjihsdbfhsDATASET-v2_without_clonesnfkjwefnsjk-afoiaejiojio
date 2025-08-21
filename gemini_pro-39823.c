//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    char c;
} Particle;

Particle particles[1000];
int particleCount = 0;

void addParticle(int x, int y, char c) {
    if (particleCount == 1000) return;
    particles[particleCount].x = x;
    particles[particleCount].y = y;
    particles[particleCount].c = c;
    particleCount++;
}

void moveParticles() {
    for (int i = 0; i < particleCount; i++) {
        particles[i].x += rand() % 3 - 1;
        particles[i].y += rand() % 3 - 1;

        if (particles[i].x < 0 || particles[i].x >= WIDTH) particles[i].x = rand() % WIDTH;
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) particles[i].y = rand() % HEIGHT;
    }
}

void drawParticles() {
    char screen[WIDTH * HEIGHT];
    memset(screen, ' ', WIDTH * HEIGHT);

    for (int i = 0; i < particleCount; i++) {
        screen[particles[i].y * WIDTH + particles[i].x] = particles[i].c;
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", screen[i * WIDTH + j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 1000; i++) {
        addParticle(rand() % WIDTH, rand() % HEIGHT, '*');
    }

    while (1) {
        moveParticles();
        drawParticles();
        usleep(100000);
    }

    return 0;
}