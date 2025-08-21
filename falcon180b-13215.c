//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 50

// Function to initialize the grid
void init_grid(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Function to print the grid
void print_grid(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of live neighbors
int count_neighbors(int grid[SIZE][SIZE], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < SIZE && y + j >= 0 && y + j < SIZE)) {
                if (grid[x + i][y + j] == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

// Function to update the grid
void update_grid(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == 1 && neighbors < 2) {
                grid[i][j] = 0;
            } else if (grid[i][j] == 0 && neighbors == 3) {
                grid[i][j] = 1;
            }
        }
    }
}

// Function to run the game
void game_of_life() {
    int grid[SIZE][SIZE];
    init_grid(grid);
    int generation = 0;
    while (1) {
        print_grid(grid);
        printf("Generation %d\n", generation++);
        update_grid(grid);
        usleep(500000);
    }
}

int main() {
    srand(time(NULL));
    game_of_life();
    return 0;
}