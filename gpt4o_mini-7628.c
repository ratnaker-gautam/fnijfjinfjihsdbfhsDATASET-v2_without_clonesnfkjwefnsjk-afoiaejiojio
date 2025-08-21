//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GRID_SIZE 10

typedef struct {
    bool open;
    bool full;
} Site;

typedef struct {
    Site grid[GRID_SIZE][GRID_SIZE];
    int open_sites;
} PercolationSystem;

void initialize_grid(PercolationSystem *system) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            system->grid[i][j].open = false;
            system->grid[i][j].full = false;
        }
    }
    system->open_sites = 0;
}

void print_grid(PercolationSystem *system) {
    printf("Current Grid State:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (system->grid[i][j].full) {
                printf("F ");
            } else if (system->grid[i][j].open) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

bool in_bounds(int x, int y) {
    return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE;
}

void open_site(PercolationSystem *system, int x, int y) {
    if (in_bounds(x, y) && !system->grid[x][y].open) {
        system->grid[x][y].open = true;
        system->open_sites++;
    }
}

void update_fullness(PercolationSystem *system) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (system->grid[0][j].open) {
            system->grid[0][j].full = true;
        }
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (system->grid[i][j].full) {
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        if ((di == 0 || dj == 0) && (di != 0 || dj != 0)) {
                            int ni = i + di;
                            int nj = j + dj;
                            if (in_bounds(ni, nj) && system->grid[ni][nj].open) {
                                system->grid[ni][nj].full = true;
                            }
                        }
                    }
                }
            }
        }
    }
}

bool percolates(PercolationSystem *system) {
    for (int j = 0; j < GRID_SIZE; j++) {
        if (system->grid[GRID_SIZE - 1][j].full) {
            return true;
        }
    }
    return false;
}

int main() {
    srand(time(NULL));
    PercolationSystem system;
    initialize_grid(&system);

    int trials = 100;
    for (int t = 0; t < trials; t++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        open_site(&system, x, y);
        update_fullness(&system);
        print_grid(&system);
        if (percolates(&system)) {
            printf("System percolates after opening %d sites!\n", system.open_sites);
            break;
        }
    }

    printf("Total open sites: %d\n", system.open_sites);
    return 0;
}