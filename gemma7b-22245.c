//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

// Define the invader structure
typedef struct invader {
    int x;
    int y;
    int direction;
    int speed;
} invader;

invader invaders[ROWS][COLS];

void initializeInvaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            invaders[r][c].x = c;
            invaders[r][c].y = r;
            invaders[r][c].direction = 1;
            invaders[r][c].speed = 1;
        }
    }
}

void moveInvaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            switch (invaders[r][c].direction) {
                case 1:
                    invaders[r][c].x++;
                    break;
                case 2:
                    invaders[r][c].x--;
                    break;
                case 3:
                    invaders[r][c].y++;
                    break;
                case 4:
                    invaders[r][c].y--;
                    break;
            }
        }
    }
}

void drawInvaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (invaders[r][c].x >= COLS - 1) {
                invaders[r][c].direction = 2;
            } else if (invaders[r][c].x <= 0) {
                invaders[r][c].direction = 1;
            }

            switch (invaders[r][c].direction) {
                case 1:
                    printf("-> ");
                    break;
                case 2:
                    printf("<- ");
                    break;
                case 3:
                    printf("^ ");
                    break;
                case 4:
                    printf("v ");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    initializeInvaders();

    for (int i = 0; i < 100; i++) {
        moveInvaders();
        drawInvaders();
    }

    return 0;
}