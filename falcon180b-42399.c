//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Define the game grid
int grid[SIZE][SIZE];

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j]) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = 0;
            if (i > 0 && grid[i-1][j]) {
                neighbors++;
            }
            if (i < SIZE-1 && grid[i+1][j]) {
                neighbors++;
            }
            if (j > 0 && grid[i][j-1]) {
                neighbors++;
            }
            if (j < SIZE-1 && grid[i][j+1]) {
                neighbors++;
            }

            if (neighbors == 3) {
                grid[i][j] = 1;
            } else if (neighbors == 2 && grid[i][j]) {
                grid[i][j] = 1;
            } else if (neighbors < 2 && grid[i][j]) {
                grid[i][j] = 0;
            } else if (neighbors == 3 &&!grid[i][j]) {
                grid[i][j] = 1;
                count++;
            }
        }
    }
    printf("Generation %d\n", count);
}

int main() {
    srand(time(NULL));
    init_grid();
    print_grid();

    for (int i = 0; i < 10; i++) {
        next_generation();
    }

    return 0;
}