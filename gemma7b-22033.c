//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

typedef struct Alien {
    int x, y;
    int direction;
} Alien;

Alien aliens[10];

void initializeAliens() {
    for (int i = 0; i < 10; i++) {
        aliens[i].x = rand() % SCREEN_WIDTH;
        aliens[i].y = rand() % SCREEN_HEIGHT;
        aliens[i].direction = rand() % 2;
    }
}

void moveAliens() {
    for (int i = 0; i < 10; i++) {
        switch (aliens[i].direction) {
            case 0:
                aliens[i].x++;
                break;
            case 1:
                aliens[i].x--;
                break;
            case 2:
                aliens[i].y++;
                break;
            case 3:
                aliens[i].y--;
                break;
        }

        if (aliens[i].x >= SCREEN_WIDTH) {
            aliens[i].direction = 1;
        }
        if (aliens[i].x <= 0) {
            aliens[i].direction = 0;
        }
        if (aliens[i].y >= SCREEN_HEIGHT) {
            aliens[i].direction = 3;
        }
        if (aliens[i].y <= 0) {
            aliens[i].direction = 2;
        }
    }
}

int main() {
    initializeAliens();
    moveAliens();

    return 0;
}