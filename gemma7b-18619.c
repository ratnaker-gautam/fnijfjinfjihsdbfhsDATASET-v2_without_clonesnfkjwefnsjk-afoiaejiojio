//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

typedef struct Ship {
    int x;
    int y;
    int direction;
} Ship;

Ship ships[2];

void initializeShips() {
    ships[0].x = MAX_WIDTH / 2;
    ships[0].y = MAX_HEIGHT - 1;
    ships[0].direction = 1;

    ships[1].x = MAX_WIDTH - 1;
    ships[1].y = MAX_HEIGHT - 1;
    ships[1].direction = -1;
}

void moveShips() {
    switch (ships[0].direction) {
        case 1:
            ships[0].x++;
            break;
        case -1:
            ships[0].x--;
            break;
    }

    switch (ships[1].direction) {
        case 1:
            ships[1].x--;
            break;
        case -1:
            ships[1].x++;
            break;
    }
}

void drawBoard() {
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            if (x == ships[0].x && y == ships[0].y) {
                printf("O ");
            } else if (x == ships[1].x && y == ships[1].y) {
                printf("X ");
            } else {
                printf(". ");
            }
        }

        printf("\n");
    }
}

int main() {
    initializeShips();

    while (1) {
        moveShips();
        drawBoard();

        if (ships[0].x == MAX_WIDTH - 1) {
            ships[0].direction = -1;
        } else if (ships[0].x == 0) {
            ships[0].direction = 1;
        }

        if (ships[1].x == 0) {
            ships[1].direction = 1;
        } else if (ships[1].x == MAX_WIDTH - 1) {
            ships[1].direction = -1;
        }

        sleep(1);
    }

    return 0;
}