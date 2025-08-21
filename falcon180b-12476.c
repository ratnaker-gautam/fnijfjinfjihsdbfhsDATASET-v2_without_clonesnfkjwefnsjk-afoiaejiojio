//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // size of the grid
#define NEIGHBORS 8 // number of neighbors

// function to initialize the grid with random cells
void init_grid(int grid[SIZE][SIZE]) {
    srand(time(NULL)); // seed the random number generator
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2; // 0 or 1
        }
    }
}

// function to print the grid
void print_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// function to count the number of neighbors of a cell
int count_neighbors(int grid[SIZE][SIZE], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE]) {
                count++;
            }
        }
    }
    return count;
}

// function to update the grid
void update_grid(int grid[SIZE][SIZE]) {
    int new_grid[SIZE][SIZE]; // create a new grid to avoid overwriting the old one
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(grid, i, j); // count the number of neighbors
            if (grid[i][j] == 1 && (neighbors < 2 || neighbors > 3)) { // if the cell is alive and has too few or too many neighbors, it dies
                new_grid[i][j] = 0;
            } else if (grid[i][j] == 0 && neighbors == 3) { // if the cell is dead and has exactly three neighbors, it comes to life
                new_grid[i][j] = 1;
            } else { // otherwise, the cell stays the same
                new_grid[i][j] = grid[i][j];
            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = new_grid[i][j]; // copy the new grid to the old one
        }
    }
}

// main function
int main() {
    int grid[SIZE][SIZE];
    init_grid(grid); // initialize the grid with random cells
    print_grid(grid); // print the initial grid
    for (int i = 0; i < 10; i++) { // run the game of life for 10 generations
        update_grid(grid);
        print_grid(grid);
    }
    return 0;
}