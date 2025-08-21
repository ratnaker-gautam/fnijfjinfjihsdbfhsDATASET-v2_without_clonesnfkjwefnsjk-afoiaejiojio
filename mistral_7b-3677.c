//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 25
#define HEIGHT 15

typedef struct {
    int alive_cells;
    bool grid[WIDTH][HEIGHT];
} cell_t;

void print_grid(const cell_t *grid) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf(grid->grid[x][y] ? "#" : ".");
        }
        printf("\n");
    }
}

void count_neighbors(int x, int y, const cell_t *grid, int *neighbors) {
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            int nx = x + i;
            int ny = y + j;
            if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) {
                continue;
            }
            if (grid->grid[nx][ny]) {
                ++*neighbors;
            }
        }
    }
    (*neighbors) -= (grid->grid[x][y] ? 1 : 0);
}

void next_generation(cell_t *grid) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int neighbors = 0;
            count_neighbors(x, y, grid, &neighbors);
            grid->grid[x][y] = (neighbors == 3 || (neighbors == 2 && grid->grid[x][y]));
        }
    }
}

int main() {
    cell_t grid = { 0 };

    // Initialize the grid with some living cells
    grid.grid[WIDTH / 2][HEIGHT / 2] = true;
    grid.grid[WIDTH / 2][HEIGHT / 2 - 1] = true;
    grid.grid[WIDTH / 2][HEIGHT / 2 + 1] = true;

    printf("Initial state:\n");
    print_grid(&grid);

    const int iterations = 10;
    for (int i = 0; i < iterations; ++i) {
        next_generation(&grid);
        printf("Iteration %d:\n", i + 1);
        print_grid(&grid);
    }

    return 0;
}