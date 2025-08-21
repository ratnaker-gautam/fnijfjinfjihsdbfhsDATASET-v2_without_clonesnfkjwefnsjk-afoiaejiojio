//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Dennis Ritchie
/* Game of Life, in a Dennis Ritchie style */
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 10

typedef enum {
    DEAD = 0,
    ALIVE
} CellState;

typedef struct {
    CellState grid[GRID_SIZE][GRID_SIZE];
} Grid;

void print_grid(Grid *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid->grid[i][j] == ALIVE ? '*' : ' ');
        }
        printf("\n");
    }
}

void update_grid(Grid *grid) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int live_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) continue;
                    if (grid->grid[(i + k) % GRID_SIZE][(j + l) % GRID_SIZE] == ALIVE) live_neighbors++;
                }
            }
            if (grid->grid[i][j] == ALIVE) {
                if (live_neighbors < 2 || live_neighbors > 3) grid->grid[i][j] = DEAD;
            } else {
                if (live_neighbors == 3) grid->grid[i][j] = ALIVE;
            }
        }
    }
}

int main() {
    Grid grid = {0};
    grid.grid[4][4] = ALIVE;
    grid.grid[4][5] = ALIVE;
    grid.grid[4][6] = ALIVE;
    grid.grid[5][4] = ALIVE;
    grid.grid[5][5] = ALIVE;
    grid.grid[5][6] = ALIVE;
    grid.grid[6][4] = ALIVE;
    grid.grid[6][5] = ALIVE;
    grid.grid[6][6] = ALIVE;
    print_grid(&grid);
    for (int i = 0; i < 10; i++) {
        update_grid(&grid);
        print_grid(&grid);
    }
    return 0;
}