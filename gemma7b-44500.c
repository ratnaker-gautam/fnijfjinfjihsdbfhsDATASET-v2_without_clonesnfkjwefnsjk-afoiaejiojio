//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

typedef struct SpaceInvaders {
    int x;
    int y;
    int direction;
    int speed;
} SpaceInvaders;

SpaceInvaders invaders[MAX_WIDTH * MAX_HEIGHT];

void draw_invaders() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        printf("%c", invaders[i].x == 0 ? '#' : '.');
    }
    printf("\n");
}

void move_invaders() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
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
    }
}

int main() {
    // Initialize invaders
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        invaders[i].x = i % MAX_WIDTH;
        invaders[i].y = 0;
        invaders[i].direction = RIGHT;
        invaders[i].speed = 1;
    }

    // Game loop
    while (1) {
        draw_invaders();
        move_invaders();
        sleep(1);
    }

    return 0;
}