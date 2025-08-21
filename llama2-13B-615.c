//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 2)
#define WINDOW_HEIGHT (CELL_SIZE * 2)

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    Coord pos;
    int alive;
} Cell;

Cell cells[WINDOW_WIDTH * WINDOW_HEIGHT];

void initCells() {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            cells[i * WINDOW_HEIGHT + j].pos.x = i * CELL_SIZE;
            cells[i * WINDOW_HEIGHT + j].pos.y = j * CELL_SIZE;
            cells[i * WINDOW_HEIGHT + j].alive = (rand() % 2) ? 1 : 0;
        }
    }
}

void drawCells() {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i * WINDOW_HEIGHT + j].alive) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void updateCells() {
    int i, j, nextAlive;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            nextAlive = 0;
            if (cells[i * WINDOW_HEIGHT + j].alive) {
                nextAlive = (rand() % 2) ? 1 : 0;
            }
            cells[i * WINDOW_HEIGHT + j].alive = nextAlive;
        }
    }
}

int main() {
    srand(time(NULL));
    initCells();
    drawCells();
    updateCells();
    drawCells();
    return 0;
}