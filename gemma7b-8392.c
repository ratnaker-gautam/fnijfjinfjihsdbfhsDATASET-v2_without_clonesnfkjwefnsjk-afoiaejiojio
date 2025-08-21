//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 5

#define BLOCK_SIZE 20

typedef struct Block {
    int x, y;
    char status;
} Block;

Block blocks[ROWS][COLS];

void initBlocks() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            blocks[r][c].x = r;
            blocks[r][c].y = c;
            blocks[r][c].status = 'o';
        }
    }
}

void drawBlocks() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            switch (blocks[r][c].status) {
                case 'o':
                    printf("o ");
                    break;
                case 'b':
                    printf("B ");
                    break;
                case 't':
                    printf("T ");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    initBlocks();
    drawBlocks();

    return 0;
}