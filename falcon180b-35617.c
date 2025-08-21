//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROP_RATE 0.5
#define NUM_DROPS 1000

int grid[SIZE][SIZE];
int num_drops;

void init_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop() {
    int i = rand() % SIZE;
    int j = rand() % SIZE;
    if (grid[i][j] == 0) {
        grid[i][j] = 1;
        num_drops++;
    }
}

void percolate() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1 && grid[i-1][j] == 1) {
                grid[i][j] = 0;
                grid[i-1][j] = 0;
            } else if (grid[i][j] == 1 && grid[i][j+1] == 1) {
                grid[i][j] = 0;
                grid[i][j+1] = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    int k;
    for (k = 0; k < NUM_DROPS; k++) {
        drop();
    }
    printf("Grid after %d drops:\n", num_drops);
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    percolate();
    printf("\nGrid after percolation:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    return 0;
}