//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POROSITY 0.7

int grid[ROWS][COLS];
int num_cells = 0;

void initialize_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j] == 1) {
                num_cells++;
            }
        }
    }
}

void display_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j, k;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                int count = 0;
                if (i > 0 && grid[i-1][j] == 1) {
                    count++;
                }
                if (i < ROWS-1 && grid[i+1][j] == 1) {
                    count++;
                }
                if (j > 0 && grid[i][j-1] == 1) {
                    count++;
                }
                if (j < COLS-1 && grid[i][j+1] == 1) {
                    count++;
                }
                if (count == 1) {
                    grid[i][j] = 0;
                    num_cells--;
                }
            }
        }
    }
}

int main() {
    initialize_grid();
    display_grid();
    percolate();
    display_grid();
    return 0;
}