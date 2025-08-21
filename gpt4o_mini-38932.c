//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20
#define INITIAL_WATER 10

typedef struct {
    int grid[GRID_SIZE][GRID_SIZE];
    int percolates;
} PercolationGrid;

void initialize_grid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            pg->grid[i][j] = 0; // Dry
        }
    }
    pg->percolates = 0; // Initially, does not percolate
}

void print_grid(PercolationGrid *pg) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (pg->grid[i][j] == 0) {
                printf("."); // Dry
            } else {
                printf("~"); // Water
            }
        }
        printf("\n");
    }
    printf("\n");
}

int valid_move(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

void pour_water(PercolationGrid *pg, int x, int y) {
    // Check bounds and if the cell is already filled with water
    if (!valid_move(x, y) || pg->grid[x][y] == 1) {
        return;
    }
    pg->grid[x][y] = 1; // Fill with water

    // Try to spread the water to neighboring cells
    pour_water(pg, x - 1, y); // Up
    pour_water(pg, x + 1, y); // Down
    pour_water(pg, x, y - 1); // Left
    pour_water(pg, x, y + 1); // Right
}

int check_percolation(PercolationGrid *pg) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (pg->grid[0][j] == 1) {
            // Check if it can reach the last row
            for (int i = 0; i < GRID_SIZE; i++) {
                if (pg->grid[i][j] == 1) {
                    // Check if there is a path through water cells
                    for (int k = i; k < GRID_SIZE; k++) {
                        if (pg->grid[k][j] == 1) {
                            return 1; // Percolates
                        }
                    }
                }
            }
        }
    }
    return 0; // Does not percolate
}

void distribute_water(PercolationGrid *pg) {
    // Randomly drop water on the first row
    srand(time(NULL));
    for (int i = 0; i < INITIAL_WATER; i++) {
        int j = rand() % GRID_SIZE;
        pour_water(pg, 0, j);
    }
}

int main() {
    PercolationGrid pg;
    initialize_grid(&pg);

    printf("The Sandy Wastes Percolation Simulator\n");
    printf("---------------------------------------\n");
    
    distribute_water(&pg);
    print_grid(&pg);

    pg.percolates = check_percolation(&pg);

    if (pg.percolates) {
        printf("Water travels through the wastelands! The grid is percolating.\n");
    } else {
        printf("The arid landscape contains no path for the water. The grid is not percolating.\n");
    }

    return 0;
}