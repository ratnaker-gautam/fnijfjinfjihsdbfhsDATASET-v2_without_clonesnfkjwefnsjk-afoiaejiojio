//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

#define SHIP_WIDTH 5
#define SHIP_HEIGHT 3

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 2

#define BORDER_WIDTH 2

typedef struct Ship {
    int x;
    int y;
    int direction;
    int bullets[MAX_WIDTH * MAX_HEIGHT];
} Ship;

Ship ships[MAX_WIDTH * MAX_HEIGHT];

void initializeShips() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        ships[i].x = -1;
        ships[i].y = -1;
        ships[i].direction = 0;
        ships[i].bullets[0] = -1;
    }
}

void moveShips() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        switch (ships[i].direction) {
            case 0:
                ships[i].x++;
                break;
            case 1:
                ships[i].x--;
                break;
            case 2:
                ships[i].y++;
                break;
            case 3:
                ships[i].y--;
                break;
        }

        if (ships[i].x >= MAX_WIDTH - SHIP_WIDTH - BORDER_WIDTH) {
            ships[i].direction = 1;
        } else if (ships[i].x <= BORDER_WIDTH) {
            ships[i].direction = 0;
        }

        if (ships[i].y >= MAX_HEIGHT - SHIP_HEIGHT - BORDER_WIDTH) {
            ships[i].direction = 3;
        } else if (ships[i].y <= BORDER_WIDTH) {
            ships[i].direction = 2;
        }
    }
}

void shootBullets() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        if (ships[i].bullets[0] != -1) {
            ships[i].bullets[0]++;
            if (ships[i].bullets[0] >= MAX_WIDTH) {
                ships[i].bullets[0] = -1;
            }
        }
    }
}

void drawShips() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        if (ships[i].x != -1 && ships[i].y != -1) {
            for (int y = ships[i].y; y < ships[i].y + SHIP_HEIGHT; y++) {
                for (int x = ships[i].x; x < ships[i].x + SHIP_WIDTH; x++) {
                    printf("#");
                }
                printf("\n");
            }
        }
    }
}

int main() {
    initializeShips();
    moveShips();
    shootBullets();
    drawShips();

    return 0;
}