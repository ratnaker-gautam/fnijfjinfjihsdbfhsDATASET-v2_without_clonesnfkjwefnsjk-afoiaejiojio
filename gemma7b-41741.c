//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: futuristic
// Futuristic Space Invaders Game Clone

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_INvadERS 10
#define BOARD_WIDTH 50

typedef struct invader {
    int x;
    int y;
    int direction;
} invader;

invader invaders[MAX_INvadERS];

void initializeInvaders() {
    for (int i = 0; i < MAX_INvadERS; i++) {
        invaders[i].x = rand() % BOARD_WIDTH;
        invaders[i].y = 0;
        invaders[i].direction = rand() % 2;
    }
}

void moveInvaders() {
    for (int i = 0; i < MAX_INvadERS; i++) {
        switch (invaders[i].direction) {
            case 0:
                invaders[i].x++;
                break;
            case 1:
                invaders[i].x--;
                break;
        }

        if (invaders[i].x > BOARD_WIDTH - 1) {
            invaders[i].direction = 1;
        }
        if (invaders[i].x < 0) {
            invaders[i].direction = 0;
        }
    }
}

void drawBoard() {
    for (int y = 0; y < invaders[0].y; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            printf(".");
        }
        printf("\n");
    }

    for (int i = 0; i < MAX_INvadERS; i++) {
        printf("o");
    }

    printf("\n");
}

int main() {
    initializeInvaders();

    while (1) {
        moveInvaders();
        drawBoard();

        if (invaders[0].y > BOARD_WIDTH - 1) {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}