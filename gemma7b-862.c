//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

typedef struct invader {
    int x;
    int y;
    int direction;
} Invader;

Invader invaders[10];

void initializeInvaders() {
    for (int i = 0; i < 10; i++) {
        invaders[i].x = SCREEN_WIDTH / 2 - 5 + i;
        invaders[i].y = SCREEN_HEIGHT - 1;
        invaders[i].direction = 1;
    }
}

void moveInvaders() {
    for (int i = 0; i < 10; i++) {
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

        if (invaders[i].x >= SCREEN_WIDTH - 1 || invaders[i].x <= 0) {
            invaders[i].direction *= -1;
        }

        if (invaders[i].y <= 0) {
            invaders[i].direction = 0;
            initializeInvaders();
        }
    }
}

void drawInvaders() {
    for (int i = 0; i < 10; i++) {
        printf("o ");
    }

    printf("\n");
}

int main() {
    initializeInvaders();

    for (int i = 0; i < 10; i++) {
        moveInvaders();
        drawInvaders();
    }

    return 0;
}