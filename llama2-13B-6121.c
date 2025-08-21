//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 10)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[WINDOW_WIDTH * WINDOW_HEIGHT];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            grid->cells[i * WINDOW_HEIGHT + j].x = i % 2 == 0 ? 1 : 0;
            grid->cells[i * WINDOW_HEIGHT + j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (grid->cells[i * WINDOW_HEIGHT + j].x == 1) {
                if (grid->cells[i * WINDOW_HEIGHT + j].y == 1) {
                    grid->cells[i * WINDOW_HEIGHT + j].x = 1;
                    grid->cells[i * WINDOW_HEIGHT + j].y = 0;
                } else if (grid->cells[i * WINDOW_HEIGHT + j].y == 0) {
                    grid->cells[i * WINDOW_HEIGHT + j].x = 0;
                    grid->cells[i * WINDOW_HEIGHT + j].y = 1;
                }
            } else {
                if (grid->cells[i * WINDOW_HEIGHT + j].y == 1) {
                    grid->cells[i * WINDOW_HEIGHT + j].x = 1;
                    grid->cells[i * WINDOW_HEIGHT + j].y = 0;
                } else if (grid->cells[i * WINDOW_HEIGHT + j].y == 0) {
                    grid->cells[i * WINDOW_HEIGHT + j].x = 0;
                    grid->cells[i * WINDOW_HEIGHT + j].y = 1;
                }
            }
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (grid->cells[i * WINDOW_HEIGHT + j].x == 1) {
                printf("X ");
            } else {
                printf("   ");
            }
            if (grid->cells[i * WINDOW_HEIGHT + j].y == 1) {
                printf("|\n");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);

    for (int i = 0; i < 1000; i++) {
        updateGrid(&grid);
        drawGrid(&grid);
        printf("Generation %d\n", i + 1);
    }

    return 0;
}