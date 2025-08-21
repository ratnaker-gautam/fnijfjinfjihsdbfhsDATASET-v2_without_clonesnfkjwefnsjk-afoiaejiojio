//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10   // size of the grid
#define P 0.6   // probability of water

int grid[N][N];   // grid of cells
int count = 0;   // number of sites with water

void createGrid() {
    srand(time(NULL));   // initialize random seed
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;   // initialize all cells to 0 (no water)
        }
    }
}

void percolate() {
    int x, y;
    for (int i = 1; i < N-1; i++) {   // loop through cells in the interior of the grid
        for (int j = 1; j < N-1; j++) {
            if (grid[i][j] == 1) {   // if cell has water
                count++;   // increment the number of sites with water
                if (grid[i][j-1] == 0 && rand() % 2 == 0) {   // check if cell below is empty and randomly decide to add water
                    grid[i][j-1] = 1;
                }
                if (grid[i][j+1] == 0 && rand() % 2 == 0) {   // check if cell above is empty and randomly decide to add water
                    grid[i][j+1] = 1;
                }
                if (grid[i-1][j] == 0 && rand() % 2 == 0) {   // check if cell to the left is empty and randomly decide to add water
                    grid[i-1][j] = 1;
                }
                if (grid[i+1][j] == 0 && rand() % 2 == 0) {   // check if cell to the right is empty and randomly decide to add water
                    grid[i+1][j] = 1;
                }
            }
        }
    }
}

void printGrid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    createGrid();   // initialize the grid
    for (int i = 0; i < N; i++) {   // add water to the top row
        grid[i][0] = 1;
    }
    percolate();   // simulate percolation
    printf("Number of sites with water: %d\n", count);
    printGrid();   // print the final grid
    return 0;
}