//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

typedef struct invader {
    int x, y, direction, speed;
    char symbol;
} invader;

invader invaders[5];

void initializeInvaders() {
    for (int i = 0; i < 5; i++) {
        invaders[i].x = 0;
        invaders[i].y = 0;
        invaders[i].direction = RIGHT;
        invaders[i].speed = 1;
        invaders[i].symbol = 'A' + i;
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
            case UP:
                invaders[i].y--;
                break;
            case DOWN:
                invaders[i].y++;
                break;
        }

        if (invaders[i].x < 0) {
            invaders[i].direction = RIGHT;
        } else if (invaders[i].x > 20) {
            invaders[i].direction = LEFT;
        }

        if (invaders[i].y < 0) {
            invaders[i].direction = UP;
        } else if (invaders[i].y > 10) {
            invaders[i].direction = DOWN;
        }
    }
}

int main() {
    initializeInvaders();

    for (int i = 0; i < 10; i++) {
        moveInvaders();
        system("clear");
        for (int j = 0; j < 5; j++) {
            printf("%c ", invaders[j].symbol);
        }
        printf("\n");
    }

    return 0;
}