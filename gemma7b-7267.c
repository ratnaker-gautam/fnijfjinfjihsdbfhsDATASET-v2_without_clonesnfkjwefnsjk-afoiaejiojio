//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define invader_SIZE 5

typedef struct invader {
    int x, y;
    char direction;
} invader;

invader invaders[invader_SIZE];

void initialize_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        invaders[i].x = rand() % GRID_SIZE;
        invaders[i].y = 0;
        invaders[i].direction = 'r';
    }
}

void move_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        switch (invaders[i].direction) {
            case 'r':
                invaders[i].x++;
                break;
            case 'l':
                invaders[i].x--;
                break;
            case 'u':
                invaders[i].y--;
                break;
            case 'd':
                invaders[i].y++;
                break;
        }

        if (invaders[i].x >= GRID_SIZE - 1) {
            invaders[i].direction = 'l';
        } else if (invaders[i].x <= 0) {
            invaders[i].direction = 'r';
        }

        if (invaders[i].y >= GRID_SIZE - 1) {
            invaders[i].direction = 'u';
        }
    }
}

void draw_invaders() {
    for (int i = 0; i < invader_SIZE; i++) {
        printf("%c ", invaders[i].x + 1, invaders[i].y + 1);
    }
    printf("\n");
}

int main() {
    initialize_invaders();
    move_invaders();
    draw_invaders();

    return 0;
}