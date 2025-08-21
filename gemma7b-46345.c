//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: intelligent
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 5
#define UP_BOUND 0
#define DOWN_BOUND 3

typedef struct invader_s {
    int x, y, direction, speed;
} invader_t;

invader_t invaders[5] = {
    {LEFT_BOUND, UP_BOUND, 1, 1},
    {RIGHT_BOUND, UP_BOUND, 1, 1},
    {LEFT_BOUND, DOWN_BOUND, 1, 1},
    {RIGHT_BOUND, DOWN_BOUND, 1, 1},
    {LEFT_BOUND, DOWN_BOUND, 1, 1}
};

void draw_invaders() {
    for (int i = 0; i < 5; i++) {
        printf("X");
    }
    printf("\n");
}

void move_invaders() {
    for (int i = 0; i < 5; i++) {
        switch (invaders[i].direction) {
            case 1:
                invaders[i].x++;
                break;
            case 2:
                invaders[i].x--;
                break;
            case 3:
                invaders[i].y--;
                break;
            case 4:
                invaders[i].y++;
                break;
        }

        if (invaders[i].x > RIGHT_BOUND) {
            invaders[i].direction = 2;
        } else if (invaders[i].x < LEFT_BOUND) {
            invaders[i].direction = 1;
        }

        if (invaders[i].y > DOWN_BOUND) {
            invaders[i].direction = 4;
        } else if (invaders[i].y < UP_BOUND) {
            invaders[i].direction = 3;
        }
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        draw_invaders();
        move_invaders();

        if (invaders[0].y > DOWN_BOUND) {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}