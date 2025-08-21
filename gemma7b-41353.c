//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 10

typedef struct invader {
    int x, y;
    char direction;
} invader;

invader invaders[ROWS][COLS];

void initializeInvaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            invaders[r][c].x = c;
            invaders[r][c].y = r;
            invaders[r][c].direction = 'H';
        }
    }
}

void moveInvaders() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            switch (invaders[r][c].direction) {
                case 'H':
                    invaders[r][c].x++;
                    break;
                case 'V':
                    invaders[r][c].y++;
                    break;
                case 'D':
                    invaders[r][c].x--;
                    break;
                case 'U':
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
                invaders[r][c].direction = 'V';
            } else if (invaders[r][c].x <= 0) {
                invaders[r][c].direction = 'D';
            }

            switch (invaders[r][c].direction) {
                case 'H':
                    printf("H");
                    break;
                case 'V':
                    printf("V");
                    break;
                case 'D':
                    printf("D");
                    break;
                case 'U':
                    printf("U");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    initializeInvaders();
    moveInvaders();
    drawInvaders();

    return 0;
}