//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define MAX_GENERATIONS 100

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[CELL_WIDTH][CELL_HEIGHT];
} Grid;

void initGrid(Grid *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            grid->cells[i][j].x = i % 2 == 0 ? 1 : 0;
            grid->cells[i][j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void applyRules(Grid *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cells[i][j].x && grid->cells[i][j].y) {
                // alive and alive
                if (rand() % 2 == 0) {
                    // survive
                    grid->cells[i][j].x = 1;
                } else {
                    // die
                    grid->cells[i][j].x = 0;
                }
            } else if (!grid->cells[i][j].x && !grid->cells[i][j].y) {
                // dead and dead
                grid->cells[i][j].x = 1;
            } else {
                // alive and dead, or dead and alive
                grid->cells[i][j].x = grid->cells[i][j].y = 0;
            }
        }
    }
}

void displayGrid(Grid *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cells[i][j].x) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    Grid grid;

    initGrid(&grid);

    for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
        applyRules(&grid);
        displayGrid(&grid);
        printf("Generation %d\n", generation);
        sleep(1);
    }

    return 0;
}