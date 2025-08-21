//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>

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

void init_grid(Grid *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            grid->cells[i][j].x = i % 2 == 0 ? 1 : 0;
            grid->cells[i][j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void apply_rules(Grid *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cells[i][j].x == 1 && grid->cells[i][j].y == 1) {
                // alive and has two alive neighbors, stay alive
                grid->cells[i][j].x = 1;
            } else if (grid->cells[i][j].x == 0 && grid->cells[i][j].y == 1) {
                // dead and has three alive neighbors, become alive
                grid->cells[i][j].x = 1;
            } else {
                // dead or alive and has less than two alive neighbors, die
                grid->cells[i][j].x = 0;
            }
        }
    }
}

void print_grid(Grid *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            printf("%d ", grid->cells[i][j].x);
        }
        printf("\n");
    }
}

int main() {
    Grid grid;

    init_grid(&grid);

    for (int generation = 0; generation < GENERATIONS; generation++) {
        apply_rules(&grid);
        print_grid(&grid);
    }

    return 0;
}