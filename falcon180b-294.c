//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define BOUND 5000

int grid[MAX_SIZE][MAX_SIZE];
int num_cells = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j] == 1) {
                num_cells++;
            }
        }
    }
}

void display() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
    printf("Number of cells: %d\n", num_cells);
}

int count_neighbors(int i, int j) {
    int count = 0;
    if (i > 0 && grid[i-1][j] == 1) {
        count++;
    }
    if (i < MAX_SIZE - 1 && grid[i+1][j] == 1) {
        count++;
    }
    if (j > 0 && grid[i][j-1] == 1) {
        count++;
    }
    if (j < MAX_SIZE - 1 && grid[i][j+1] == 1) {
        count++;
    }
    return count;
}

int main() {
    init();
    display();
    int i, j;
    for (int k = 0; k < BOUND; k++) {
        for (i = 0; i < MAX_SIZE; i++) {
            for (j = 0; j < MAX_SIZE; j++) {
                int neighbors = count_neighbors(i, j);
                if (grid[i][j] == 1 && neighbors >= 2) {
                    grid[i][j] = 0;
                } else if (grid[i][j] == 0 && neighbors == 3) {
                    grid[i][j] = 1;
                    num_cells++;
                }
            }
        }
        display();
    }
    return 0;
}