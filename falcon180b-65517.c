//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50
#define NUM_NEIGHBORS 8

int grid[MAX_ROWS][MAX_COLS];
int num_live_cells = 0;
int num_dead_cells = 0;

void initialize_grid() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = rand() % 2; // initialize with random values
            if (grid[i][j] == 1) {
                num_live_cells++;
            } else {
                num_dead_cells++;
            }
        }
    }
}

int count_live_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int row = (x + i + MAX_ROWS) % MAX_ROWS; // wrap around the edges
            int col = (y + j + MAX_COLS) % MAX_COLS;
            if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS) {
                count += grid[row][col];
            }
        }
    }
    return count;
}

void update_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int live_neighbors = count_live_neighbors(i, j);
            if (grid[i][j] == 1) {
                if (live_neighbors < 2) {
                    grid[i][j] = 0;
                    num_live_cells--;
                } else if (live_neighbors > 3) {
                    grid[i][j] = 0;
                    num_live_cells--;
                }
            } else {
                if (live_neighbors == 3) {
                    grid[i][j] = 1;
                    num_live_cells++;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    initialize_grid();
    int num_generations = 0;
    while (num_live_cells > 0) {
        update_grid();
        num_generations++;
        printf("Generation %d:\n", num_generations);
        print_grid();
        printf("\n");
        printf("Number of live cells: %d\n", num_live_cells);
        printf("Number of dead cells: %d\n", num_dead_cells);
        printf("\n");
    }
    return 0;
}