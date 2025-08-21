//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define INITIAL_FILL_PROBABILITY 0.4

typedef struct {
    int open; // 0 for blocked, 1 for open
    int full; // 0 for not full, 1 for full
} Site;

typedef struct {
    Site grid[HEIGHT][WIDTH];
} PercolationGrid;

void initialize_grid(PercolationGrid* grid) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid->grid[i][j].open = (rand() / (double)RAND_MAX) < INITIAL_FILL_PROBABILITY ? 0 : 1;
            grid->grid[i][j].full = 0;
        }
    }
}

void display_grid(const PercolationGrid* grid) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid->grid[i][j].full) {
                printf("F ");
            } else if (grid->grid[i][j].open) {
                printf("O ");
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
}

int is_valid(int x, int y) {
    return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}

void fill_site(PercolationGrid* grid, int x, int y) {
    if (!is_valid(x, y) || grid->grid[x][y].full || !grid->grid[x][y].open) {
        return;
    }
    
    grid->grid[x][y].full = 1;

    fill_site(grid, x - 1, y);
    fill_site(grid, x + 1, y);
    fill_site(grid, x, y - 1);
    fill_site(grid, x, y + 1);
}

int percolates(PercolationGrid* grid) {
    for (int j = 0; j < WIDTH; j++) {
        if (grid->grid[0][j].open) {
            fill_site(grid, 0, j);
        }
    }

    for (int j = 0; j < WIDTH; j++) {
        if (grid->grid[HEIGHT - 1][j].full) {
            return 1; // Percolates
        }
    }

    return 0; // Does not percolate
}

int main() {
    srand(time(NULL));

    PercolationGrid grid;
    initialize_grid(&grid);
    
    printf("Initial Percolation Grid:\n");
    display_grid(&grid);
    
    if (percolates(&grid)) {
        printf("The system percolates!\n");
    } else {
        printf("The system does not percolate.\n");
    }

    printf("\nResulting Percolation Grid:\n");
    display_grid(&grid);

    return 0;
}