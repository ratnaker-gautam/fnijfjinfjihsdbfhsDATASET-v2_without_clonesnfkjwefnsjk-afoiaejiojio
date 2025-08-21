//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define GENERATIONS 100

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[CELL_WIDTH][CELL_HEIGHT];
} Grid;

void initGrid(Grid* grid) {
    int i, j;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            grid->cells[i][j].x = i * CELL_WIDTH / 10;
            grid->cells[i][j].y = j * CELL_HEIGHT / 10;
        }
    }
}

void applyRules(Grid* grid) {
    int i, j;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            int aliveNeighbors = 0;
            if (i - 1 >= 0 && grid->cells[i - 1][j].x == grid->cells[i][j].x) {
                aliveNeighbors++;
            }
            if (i + 1 < CELL_WIDTH && grid->cells[i + 1][j].x == grid->cells[i][j].x) {
                aliveNeighbors++;
            }
            if (j - 1 >= 0 && grid->cells[i][j - 1].x == grid->cells[i][j].x) {
                aliveNeighbors++;
            }
            if (j + 1 < CELL_HEIGHT && grid->cells[i][j + 1].x == grid->cells[i][j].x) {
                aliveNeighbors++;
            }
            if (aliveNeighbors == 2 || aliveNeighbors == 3) {
                grid->cells[i][j].x += CELL_WIDTH / 10;
            } else if (aliveNeighbors == 0) {
                grid->cells[i][j].x -= CELL_WIDTH / 10;
            }
        }
    }
}

void drawGrid(Grid* grid) {
    int i, j;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            printf("%d ", grid->cells[i][j].x);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);
    for (int i = 0; i < GENERATIONS; i++) {
        applyRules(&grid);
        drawGrid(&grid);
    }
    return 0;
}