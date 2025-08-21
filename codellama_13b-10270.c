//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define MAX_PERCENT 100

void print_grid(int grid[SIZE][SIZE]);
int is_percolated(int grid[SIZE][SIZE]);

int main() {
    int grid[SIZE][SIZE] = {0};
    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 2) {
                grid[i][j] = 1;
            }
        }
    }

    print_grid(grid);

    if (is_percolated(grid)) {
        printf("The grid is percolated.\n");
    } else {
        printf("The grid is not percolated.\n");
    }

    return 0;
}

void print_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j]) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

int is_percolated(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (grid[i][0] && grid[i][SIZE - 1]) {
            return 1;
        }
    }
    return 0;
}