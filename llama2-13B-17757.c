//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    int x;
    int y;
    int alive;
} Cell;

Cell cells[WIDTH * HEIGHT];

void initCells() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            cells[i * HEIGHT + j].x = i;
            cells[i * HEIGHT + j].y = j;
            cells[i * HEIGHT + j].alive = (rand() % 2) ? 1 : 0;
        }
    }
}

void updateCells() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (cells[i * HEIGHT + j].alive) {
                if (rand() % 2) {
                    cells[i * HEIGHT + j].alive = 0;
                } else {
                    cells[i * HEIGHT + j].alive = 1;
                }
            }
        }
    }
}

void drawCells() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (cells[i * HEIGHT + j].alive) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initCells();
    for (int i = 0; i < 100; i++) {
        updateCells();
        drawCells();
    }
    return 0;
}