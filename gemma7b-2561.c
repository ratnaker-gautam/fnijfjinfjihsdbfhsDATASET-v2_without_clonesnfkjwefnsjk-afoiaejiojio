//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 10

#define NUM_INvaders 5

typedef struct Invader {
    int x;
    int y;
    int direction;
} Invader;

Invader invaders[NUM_INvaders];

void initialize_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        invaders[i].x = LEFT_BOUND + i;
        invaders[i].y = 0;
        invaders[i].direction = 1;
    }
}

void move_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        switch (invaders[i].direction) {
            case 1:
                invaders[i].x++;
                break;
            case -1:
                invaders[i].x--;
                break;
            case 0:
                invaders[i].y++;
                break;
        }

        if (invaders[i].x > RIGHT_BOUND) {
            invaders[i].direction = -1;
        } else if (invaders[i].x < LEFT_BOUND) {
            invaders[i].direction = 1;
        }
    }
}

int main() {
    initialize_invaders();

    while (!invaders[0].y) {
        move_invaders();

        // Draw the invaders
        for (int i = 0; i < NUM_INvaders; i++) {
            printf("X");
        }

        printf("\n");
    }

    return 0;
}