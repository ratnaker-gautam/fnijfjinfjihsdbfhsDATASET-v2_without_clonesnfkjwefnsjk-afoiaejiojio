//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define CELL_SIZE 5

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[WIDTH][HEIGHT];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid->cells[i][j].x = i * CELL_SIZE;
            grid->cells[i][j].y = j * CELL_SIZE;
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf(" %d ", grid->cells[i][j].x);
        }
        printf("\n");
    }
    printf("\n");
}

void updateGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->cells[i][j].x <= 0 || grid->cells[i][j].x + CELL_SIZE >= WIDTH * CELL_SIZE) {
                grid->cells[i][j].x = (i * CELL_SIZE) + (CELL_SIZE / 2);
            }
            if (grid->cells[i][j].y <= 0 || grid->cells[i][j].y + CELL_SIZE >= HEIGHT * CELL_SIZE) {
                grid->cells[i][j].y = (j * CELL_SIZE) + (CELL_SIZE / 2);
            }
            if (grid->cells[i][j].x < grid->cells[i][j].x + CELL_SIZE &&
                    grid->cells[i][j].y < grid->cells[i][j].y + CELL_SIZE) {
                grid->cells[i][j].x += CELL_SIZE;
                grid->cells[i][j].y += CELL_SIZE;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);
    drawGrid(&grid);

    for (int i = 0; i < 100; i++) {
        updateGrid(&grid);
        drawGrid(&grid);
    }

    return 0;
}