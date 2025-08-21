//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

typedef struct Alien {
    int x, y;
    int direction;
    int speed;
} Alien;

void initializeAliens(Alien *aliens) {
    aliens->x = MAX_WIDTH / 2;
    aliens->y = MAX_HEIGHT - 1;
    aliens->direction = 1;
    aliens->speed = 1;
}

void moveAliens(Alien *aliens) {
    switch (aliens->direction) {
        case 1:
            aliens->x++;
            break;
        case 2:
            aliens->x--;
            break;
        case 3:
            aliens->y--;
            break;
        case 4:
            aliens->y++;
            break;
    }

    if (aliens->x >= MAX_WIDTH - 1) {
        aliens->direction = 2;
    } else if (aliens->x <= 0) {
        aliens->direction = 1;
    }

    if (aliens->y <= 0) {
        aliens->direction = 4;
    } else if (aliens->y >= MAX_HEIGHT - 1) {
        aliens->direction = 3;
    }
}

void drawAliens(Alien *aliens) {
    printf("(");
    for (int i = 0; i < MAX_WIDTH; i++) {
        for (int j = 0; j < MAX_HEIGHT; j++) {
            if (aliens->x == i && aliens->y == j) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
    }
    printf(")\n");
}

int main() {
    Alien aliens;
    initializeAliens(&aliens);

    for (int i = 0; i < 10; i++) {
        moveAliens(&aliens);
        drawAliens(&aliens);
    }

    return 0;
}