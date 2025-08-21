//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: relaxed
/*
 * A relaxed C Game of Life program
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define NUM_CELLS (GRID_SIZE * GRID_SIZE)
#define ALIVE_CELL 1
#define DEAD_CELL 0

int grid[GRID_SIZE][GRID_SIZE];

void print_grid(void) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void populate_grid(void) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (rand() % 2) {
                grid[i][j] = ALIVE_CELL;
            } else {
                grid[i][j] = DEAD_CELL;
            }
        }
    }
}

int count_neighbors(int x, int y) {
    int i, j, count = 0;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (x + i >= 0 && x + i < GRID_SIZE && y + j >= 0 && y + j < GRID_SIZE) {
                count += grid[x + i][y + j];
            }
        }
    }
    count -= grid[x][y];
    return count;
}

void update_grid(void) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            int count = count_neighbors(i, j);
            if (grid[i][j] == ALIVE_CELL && (count < 2 || count > 3)) {
                grid[i][j] = DEAD_CELL;
            } else if (grid[i][j] == DEAD_CELL && count == 3) {
                grid[i][j] = ALIVE_CELL;
            }
        }
    }
}

int main(void) {
    int i, j;
    populate_grid();
    print_grid();
    for (i = 0; i < 10; i++) {
        update_grid();
        print_grid();
        sleep(1);
    }
    return 0;
}