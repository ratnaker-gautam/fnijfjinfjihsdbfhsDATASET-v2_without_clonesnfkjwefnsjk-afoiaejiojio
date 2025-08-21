//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // size of the grid
#define NEIGHBOURS 8 // number of neighbours for each cell

int grid[SIZE][SIZE]; // the grid of cells
int next_grid[SIZE][SIZE]; // the grid for the next generation

// function to initialize the grid with random values
void init_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2; // 0 = dead, 1 = alive
        }
    }
}

// function to print the grid to the console
void print_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// function to count the number of alive neighbours for a given cell
int count_neighbours(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < SIZE) && (y + j >= 0 && y + j < SIZE)) {
                count += grid[x + i][y + j];
            }
        }
    }
    return count;
}

// function to calculate the next generation of cells
void next_generation() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int count = count_neighbours(i, j);
            if (grid[i][j] == 1 && count < 2) {
                next_grid[i][j] = 0; // cell dies
            } else if (grid[i][j] == 0 && count == 3) {
                next_grid[i][j] = 1; // cell is born
            } else {
                next_grid[i][j] = grid[i][j]; // cell survives
            }
        }
    }
}

// main function to run the game of life
int main() {
    init_grid();
    int generation = 0;
    while (1) {
        print_grid();
        next_generation();
        generation++;
        if (generation == 10) {
            break;
        }
    }
    return 0;
}