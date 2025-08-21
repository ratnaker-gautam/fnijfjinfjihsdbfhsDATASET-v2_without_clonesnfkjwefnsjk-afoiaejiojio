//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_SIZE (CELL_SIZE * 20)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[WINDOW_SIZE][WINDOW_SIZE];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_SIZE; i++) {
        for (j = 0; j < WINDOW_SIZE; j++) {
            grid->cells[i][j].x = i % 2 == 0 ? 1 : 0;
            grid->cells[i][j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_SIZE; i++) {
        for (j = 0; j < WINDOW_SIZE; j++) {
            if (grid->cells[i][j].x == 1) {
                printf("X");
            } else {
                printf("O");
            }
        }
        printf("\n");
    }
}

void updateGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_SIZE; i++) {
        for (j = 0; j < WINDOW_SIZE; j++) {
            if (grid->cells[i][j].x == 1) {
                if (i + j >= WINDOW_SIZE - 1) {
                    grid->cells[i][j].x = 0;
                } else {
                    grid->cells[i][j].x = grid->cells[i + 1][j].x;
                }
            } else {
                if (i + j >= WINDOW_SIZE - 1) {
                    grid->cells[i][j].x = 1;
                } else {
                    grid->cells[i][j].x = grid->cells[i - 1][j].x;
                }
            }
        }
    }
}

int main() {
    Grid grid;
    initGrid(&grid);
    drawGrid(&grid);

    while (1) {
        updateGrid(&grid);
        drawGrid(&grid);
        printf("Press Enter to continue...");
        getchar();
    }

    return 0;
}