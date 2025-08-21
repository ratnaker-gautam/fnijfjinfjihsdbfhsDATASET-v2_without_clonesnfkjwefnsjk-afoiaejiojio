//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROP_RATE 0.5
#define NUM_DROPS 1000

int grid[SIZE][SIZE];
int drops;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop() {
    int x = rand() % SIZE;
    int y = rand() % SIZE;

    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        drops++;
    }
}

void percolate() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i-1][j] == 0) {
                    grid[i-1][j] = 1;
                    grid[i][j] = 0;
                } else if (i < SIZE - 1 && grid[i+1][j] == 0) {
                    grid[i+1][j] = 1;
                    grid[i][j] = 0;
                } else if (j > 0 && grid[i][j-1] == 0) {
                    grid[i][j-1] = 1;
                    grid[i][j] = 0;
                } else if (j < SIZE - 1 && grid[i][j+1] == 0) {
                    grid[i][j+1] = 1;
                    grid[i][j] = 0;
                }
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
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
    srand(time(NULL));

    init_grid();

    for (int i = 0; i < NUM_DROPS; i++) {
        add_drop();
    }

    printf("Drops: %d\n", drops);

    percolate();

    print_grid();

    return 0;
}