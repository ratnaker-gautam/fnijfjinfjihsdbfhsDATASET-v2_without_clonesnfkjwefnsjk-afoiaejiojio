//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: future-proof
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 20

typedef struct Alien {
    int x;
    int y;
    int direction;
} Alien;

Alien aliens[50];

void initializeAliens() {
    for (int i = 0; i < 50; i++) {
        aliens[i].x = rand() % SCREEN_WIDTH;
        aliens[i].y = rand() % SCREEN_HEIGHT;
        aliens[i].direction = rand() % 2;
    }
}

void moveAliens() {
    for (int i = 0; i < 50; i++) {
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

void drawAliens() {
    for (int i = 0; i < 50; i++) {
        printf("o ");
    }
    printf("\n");
}

int main() {
    initializeAliens();
    moveAliens();
    drawAliens();

    return 0;
}