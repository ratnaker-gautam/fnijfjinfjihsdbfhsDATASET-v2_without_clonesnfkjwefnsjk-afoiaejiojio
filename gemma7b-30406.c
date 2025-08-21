//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 5

typedef struct invader {
    int x;
    int y;
    int direction;
    int speed;
} invader;

invader invaders[5];

void initializeInvaders() {
    for (int i = 0; i < 5; i++) {
        invaders[i].x = LEFT_BOUND + i;
        invaders[i].y = 0;
        invaders[i].direction = 1;
        invaders[i].speed = 1;
    }
}

void moveInvaders() {
    for (int i = 0; i < 5; i++) {
        switch (invaders[i].direction) {
            case 1:
                invaders[i].x++;
                break;
            case -1:
                invaders[i].x--;
                break;
            case 2:
                invaders[i].y++;
                break;
        }

        if (invaders[i].x > RIGHT_BOUND) {
            invaders[i].direction = -1;
        } else if (invaders[i].x < LEFT_BOUND) {
            invaders[i].direction = 1;
        }

        if (invaders[i].y > 5) {
            // Game over
            printf("Game over!");
            exit(0);
        }
    }
}

int main() {
    initializeInvaders();

    while (1) {
        moveInvaders();
        sleep(0.1);
    }

    return 0;
}