//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

#define NUM_INvaders 10

typedef struct invader {
    int x;
    int y;
    int direction;
} invader;

invader invaders[NUM_INvaders];

void initialize_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        invaders[i].x = rand() % RIGHT_BOUND;
        invaders[i].y = 0;
        invaders[i].direction = rand() % 2;
    }
}

void move_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        switch (invaders[i].direction) {
            case 0:
                invaders[i].x++;
                break;
            case 1:
                invaders[i].x--;
                break;
        }

        if (invaders[i].x < LEFT_BOUND || invaders[i].x > RIGHT_BOUND) {
            invaders[i].direction = (invaders[i].direction + 1) % 2;
        }

        invaders[i].y++;
    }
}

void draw_invaders() {
    for (int i = 0; i < NUM_INvaders; i++) {
        printf("(");
        printf("%d", invaders[i].x);
        printf(", ");
        printf("%d)", invaders[i].y);
        printf(")\n");
    }
}

int main() {
    initialize_invaders();
    move_invaders();
    draw_invaders();

    return 0;
}