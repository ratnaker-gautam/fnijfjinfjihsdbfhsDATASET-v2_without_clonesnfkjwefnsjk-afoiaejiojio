//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define GRATITUDE_WIDTH 100
#define GRATITUDE_HEIGHT 100

typedef struct {
    int x;
    int y;
    int size;
} Cell;

typedef struct {
    Cell cells[GRATITUDE_WIDTH][GRATITUDE_HEIGHT];
} Grid;

void initGrid(Grid* grid) {
    int i, j;

    for (i = 0; i < GRATITUDE_WIDTH; i++) {
        for (j = 0; j < GRATITUDE_HEIGHT; j++) {
            grid->cells[i][j].x = i * 10;
            grid->cells[i][j].y = j * 10;
            grid->cells[i][j].size = 10;
        }
    }
}

void drawGrid(Grid* grid) {
    int i, j;

    for (i = 0; i < GRATITUDE_WIDTH; i++) {
        for (j = 0; j < GRATITUDE_HEIGHT; j++) {
            printf("{%d, %d} ", grid->cells[i][j].x, grid->cells[i][j].y);
        }
        printf("\n");
    }
}

void updateGrid(Grid* grid) {
    int i, j;

    for (i = 0; i < GRATITUDE_WIDTH; i++) {
        for (j = 0; j < GRATITUDE_HEIGHT; j++) {
            if (grid->cells[i][j].size > 0) {
                grid->cells[i][j].size--;
            }
        }
    }
}

void drawCell(Cell cell) {
    printf("{%d, %d} ", cell.x, cell.y);
}

int main() {
    Grid grid;

    initGrid(&grid);

    while (1) {
        updateGrid(&grid);
        drawGrid(&grid);
        drawCell(grid.cells[50][50]);
        printf("Gratitude is the memory of the heart.");
        sleep(1);
    }

    return 0;
}