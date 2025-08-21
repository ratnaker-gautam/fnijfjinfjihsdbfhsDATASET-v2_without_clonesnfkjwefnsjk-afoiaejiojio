//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 10

typedef struct invader_s {
    int x, y, dx, dy;
    char symbol;
} invader_t;

invader_t invaders[BOARD_SIZE];

void initialize_invaders() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        invaders[i].x = -1;
        invaders[i].y = -1;
        invaders[i].dx = 1;
        invaders[i].dy = 1;
        invaders[i].symbol = ' ';
    }
}

void move_invaders() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        invaders[i].x += invaders[i].dx;
        invaders[i].y += invaders[i].dy;

        if (invaders[i].x >= BOARD_SIZE - 1) {
            invaders[i].dx = -1;
        } else if (invaders[i].x <= 0) {
            invaders[i].dx = 1;
        }

        if (invaders[i].y >= BOARD_SIZE - 1) {
            invaders[i].dy = -1;
        } else if (invaders[i].y <= 0) {
            invaders[i].dy = 1;
        }
    }
}

void draw_invaders() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%c ", invaders[i].symbol);
    }
    printf("\n");
}

int main() {
    initialize_invaders();

    for (int i = 0; i < 10; i++) {
        move_invaders();
        draw_invaders();
    }

    return 0;
}