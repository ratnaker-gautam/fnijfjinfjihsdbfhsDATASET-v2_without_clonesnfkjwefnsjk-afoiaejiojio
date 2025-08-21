//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

// Define the invaders' movement direction
enum direction { LEFT, RIGHT, DOWN };

// Define the invaders' states
enum state { ALIVE, DEAD };

typedef struct invader {
    int x;
    int y;
    enum direction dir;
    enum state state;
} invader;

invader invaders[MAX_WIDTH * MAX_HEIGHT];

void initializeInvaders() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        invaders[i].x = -1;
        invaders[i].y = -1;
        invaders[i].dir = RIGHT;
        invaders[i].state = ALIVE;
    }
}

void moveInvaders() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        switch (invaders[i].dir) {
            case LEFT:
                invaders[i].x--;
                break;
            case RIGHT:
                invaders[i].x++;
                break;
            case DOWN:
                invaders[i].y++;
                break;
        }

        if (invaders[i].x >= MAX_WIDTH - 1) {
            invaders[i].dir = LEFT;
        } else if (invaders[i].x <= 0) {
            invaders[i].dir = RIGHT;
        }

        if (invaders[i].y >= MAX_HEIGHT - 1) {
            invaders[i].state = DEAD;
        }
    }
}

void drawInvaders() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        if (invaders[i].state == ALIVE) {
            printf("O ");
        } else {
            printf("X ");
        }
    }

    printf("\n");
}

int main() {
    initializeInvaders();

    while (1) {
        moveInvaders();
        drawInvaders();

        if (invaders[0].state == DEAD) {
            printf("Game Over!");
            break;
        }

        sleep(1);
    }

    return 0;
}