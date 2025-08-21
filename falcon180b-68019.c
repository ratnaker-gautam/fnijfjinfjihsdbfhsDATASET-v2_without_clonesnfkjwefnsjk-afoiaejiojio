//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50

int grid[SIZE][SIZE];

void init_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    int i, j, count;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            count = 0;
            if (i > 0 && grid[i-1][j] == 1)
                count++;
            if (i < SIZE-1 && grid[i+1][j] == 1)
                count++;
            if (j > 0 && grid[i][j-1] == 1)
                count++;
            if (j < SIZE-1 && grid[i][j+1] == 1)
                count++;
            if (count == 3 || count == 2 && grid[i][j] == 1)
                grid[i][j] = 1;
            else
                grid[i][j] = 0;
        }
    }
}

int main() {
    init_grid();
    print_grid();
    next_generation();
    print_grid();
    return 0;
}