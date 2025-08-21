//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10 // size of the grid
#define DROPS 100 // number of drops

// function prototypes
void init(int grid[][SIZE]);
void display(int grid[][SIZE]);
int count_neighbors(int grid[][SIZE], int x, int y);
void percolate(int grid[][SIZE], int x, int y);

int main() {
    srand(time(NULL));
    int grid[SIZE][SIZE] = {0}; // initialize the grid with 0s
    init(grid); // initialize the grid with random 1s and 0s
    display(grid); // display the initial grid
    for (int i = 0; i < DROPS; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (grid[x][y] == 1);
        grid[x][y] = 1;
        percolate(grid, x, y); // percolate the drop
    }
    return 0;
}

void init(int grid[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2; // initialize each cell with a random 0 or 1
        }
    }
}

void display(int grid[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int grid[][SIZE], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE] == 1) {
                count++;
            }
        }
    }
    return count;
}

void percolate(int grid[][SIZE], int x, int y) {
    if (grid[x][y] == 1) {
        grid[x][y] = 2; // mark the cell as percolated
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if ((i!= 0 || j!= 0) && grid[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE] == 0 && count_neighbors(grid, x, y) == 1) {
                    grid[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE] = 2; // percolate to neighboring cells
                    percolate(grid, (x + i + SIZE) % SIZE, (y + j + SIZE) % SIZE); // continue percolating
                }
            }
        }
    }
}