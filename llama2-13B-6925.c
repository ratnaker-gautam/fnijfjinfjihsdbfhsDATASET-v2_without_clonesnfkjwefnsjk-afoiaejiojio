//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complete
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

typedef struct {
    Cell cells[WIDTH * HEIGHT];
} Grid;

void initGrid(Grid *grid) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid->cells[i * HEIGHT + j].x = i;
            grid->cells[i * HEIGHT + j].y = j;
            grid->cells[i * HEIGHT + j].alive = (rand() % 2) == 0;
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int aliveNeighbors = 0;

            if (i - 1 >= 0 && grid->cells[i - 1 * HEIGHT + j].alive) {
                aliveNeighbors++;
            }

            if (i + 1 < WIDTH && grid->cells[i + 1 * HEIGHT + j].alive) {
                aliveNeighbors++;
            }

            if (j - 1 >= 0 && grid->cells[i * HEIGHT + j - 1].alive) {
                aliveNeighbors++;
            }

            if (j + 1 < HEIGHT && grid->cells[i * HEIGHT + j + 1].alive) {
                aliveNeighbors++;
            }

            grid->cells[i * HEIGHT + j].alive = (aliveNeighbors == 2 || aliveNeighbors == 3);
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->cells[i * HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int main() {
    Grid grid;

    srand(time(NULL));

    initGrid(&grid);

    for (int i = 0; i < 100; i++) {
        updateGrid(&grid);
        drawGrid(&grid);
    }

    return 0;
}