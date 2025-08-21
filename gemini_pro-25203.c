//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    int dx, dy;
    int shape;
} Invader;

Invader invaders[100];
int numInvaders = 0;

void initInvaders() {
    for (int i = 0; i < numInvaders; i++) {
        invaders[i].x = rand() % WIDTH;
        invaders[i].y = rand() % HEIGHT;
        invaders[i].dx = 1;
        invaders[i].dy = 1;
        invaders[i].shape = rand() % 3;
    }
}

void drawInvaders() {
    for (int i = 0; i < numInvaders; i++) {
        switch (invaders[i].shape) {
            case 0:
                printf("O");
                break;
            case 1:
                printf("X");
                break;
            case 2:
                printf("#");
                break;
        }
    }
}

void updateInvaders() {
    for (int i = 0; i < numInvaders; i++) {
        invaders[i].x += invaders[i].dx;
        invaders[i].y += invaders[i].dy;
        if (invaders[i].x < 0 || invaders[i].x >= WIDTH) {
            invaders[i].dx *= -1;
        }
        if (invaders[i].y < 0 || invaders[i].y >= HEIGHT) {
            invaders[i].dy *= -1;
        }
    }
}

int main() {
    srand(time(NULL));
    numInvaders = 10;
    initInvaders();

    while (1) {
        drawInvaders();
        updateInvaders();
        usleep(100000);
    }

    return 0;
}