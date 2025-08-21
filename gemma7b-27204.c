//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1
#define DOWN 2
#define UP 3

typedef struct invader {
    int x, y;
    int direction;
    char symbol;
} invader;

invader invaders[5];

void initializeInvaders() {
    for (int i = 0; i < 5; i++) {
        invaders[i].x = i + 1;
        invaders[i].y = 0;
        invaders[i].direction = RIGHT;
        invaders[i].symbol = 'o';
    }
}

void moveInvaders() {
    for (int i = 0; i < 5; i++) {
        switch (invaders[i].direction) {
            case LEFT:
                invaders[i].x--;
                break;
            case RIGHT:
                invaders[i].x++;
                break;
            case DOWN:
                invaders[i].y++;
                break;
            case UP:
                invaders[i].y--;
                break;
        }

        if (invaders[i].x > 20) {
            invaders[i].direction = LEFT;
        } else if (invaders[i].x < 0) {
            invaders[i].direction = RIGHT;
        }

        if (invaders[i].y > 10) {
            invaders[i].direction = UP;
        } else if (invaders[i].y < 0) {
            invaders[i].direction = DOWN;
        }
    }
}

void drawInvaders() {
    for (int i = 0; i < 5; i++) {
        printf("%c ", invaders[i].symbol);
    }
    printf("\n");
}

int main() {
    initializeInvaders();

    for (int i = 0; i < 10; i++) {
        moveInvaders();
        drawInvaders();
        sleep(1);
    }

    return 0;
}