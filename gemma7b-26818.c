//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

#define NUM_INVADERS 10

typedef struct invader {
    int x;
    int y;
    int direction;
} Invader;

Invader invaders[NUM_INVADERS];

void initializeInvaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].x = i * 2;
        invaders[i].y = HEIGHT - 1;
        invaders[i].direction = 1;
    }
}

void moveInvaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        switch (invaders[i].direction) {
            case 1:
                invaders[i].x++;
                break;
            case -1:
                invaders[i].x--;
                break;
            case 0:
                invaders[i].y--;
                break;
        }

        if (invaders[i].x >= WIDTH - 1) {
            invaders[i].direction = -1;
        }

        if (invaders[i].x <= 0) {
            invaders[i].direction = 1;
        }
    }
}

void drawInvaders() {
    for (int i = 0; i < NUM_INVADERS; i++) {
        printf("O ");
    }

    printf("\n");
}

int main() {
    initializeInvaders();

    while (1) {
        moveInvaders();
        drawInvaders();

        if (invaders[0].y == HEIGHT - 1) {
            printf("Game Over!\n");
            break;
        }

        sleep(0.1);
    }

    return 0;
}