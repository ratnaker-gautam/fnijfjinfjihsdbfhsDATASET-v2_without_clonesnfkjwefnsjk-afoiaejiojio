//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

int grid[SIZE][SIZE];
int num_filled = 0;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void display_grid() {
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

void add_cell(int x, int y) {
    grid[x][y] = 1;
    num_filled++;
}

void percolate() {
    int x, y;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                add_cell(i - 1, j);
                add_cell(i + 1, j);
                add_cell(i, j - 1);
                add_cell(i, j + 1);
            }
        }
    }
}

int main() {
    srand(time(NULL));

    init_grid();
    int x, y;
    for (int i = 0; i < 50; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        add_cell(x, y);
    }

    printf("Before Percolation:\n");
    display_grid();

    percolate();

    printf("After Percolation:\n");
    display_grid();

    printf("Number of Filled Cells: %d\n", num_filled);

    return 0;
}