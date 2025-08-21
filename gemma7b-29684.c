//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 50
#define HEIGHT 20

typedef struct invader {
    int x, y;
    char direction;
} invader;

invader invaders[WIDTH * HEIGHT];

void initializeInvaders() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        invaders[i].x = i % WIDTH;
        invaders[i].y = HEIGHT - 1;
        invaders[i].direction = 'H';
    }
}

void moveInvaders() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        switch (invaders[i].direction) {
            case 'H':
                invaders[i].x++;
                break;
            case 'L':
                invaders[i].x--;
                break;
            case 'U':
                invaders[i].y--;
                break;
            case 'D':
                invaders[i].y++;
                break;
        }

        if (invaders[i].x >= WIDTH - 1) {
            invaders[i].direction = 'L';
        } else if (invaders[i].x <= 0) {
            invaders[i].direction = 'H';
        }

        if (invaders[i].y <= 0) {
            invaders[i].direction = 'U';
        } else if (invaders[i].y >= HEIGHT - 1) {
            invaders[i].direction = 'D';
        }
    }
}

int main() {
    initializeInvaders();
    moveInvaders();

    return 0;
}