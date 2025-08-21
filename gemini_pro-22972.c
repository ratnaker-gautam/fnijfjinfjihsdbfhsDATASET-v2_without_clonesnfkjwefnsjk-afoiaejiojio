//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define GRID_SIZE 512

typedef uint8_t cell_t;

static cell_t grid[GRID_SIZE][GRID_SIZE];

static void init_grid(void)
{
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

static int count_neighbors(int x, int y)
{
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE) {
                count += grid[i][j];
            }
        }
    }
    count -= grid[x][y];
    return count;
}

static void update_grid(void)
{
    cell_t new_grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j]) {
                new_grid[i][j] = (neighbors == 2 || neighbors == 3);
            } else {
                new_grid[i][j] = (neighbors == 3);
            }
        }
    }
    memcpy(grid, new_grid, sizeof(grid));
}

static void print_grid(void)
{
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j] ? '*' : ' ');
        }
        printf("\n");
    }
}

int main(void)
{
    init_grid();
    for (int i = 0; i < 100; i++) {
        update_grid();
        print_grid();
    }
    return 0;
}