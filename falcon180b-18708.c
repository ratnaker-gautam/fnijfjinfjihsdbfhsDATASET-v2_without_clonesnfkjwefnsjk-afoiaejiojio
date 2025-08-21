//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20

int grid[SIZE][SIZE];
int num_cells = 0;

void init_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_cell(int x, int y) {
    grid[x][y] = 1;
    num_cells++;
}

void display_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) count++;
    if (x < SIZE-1 && grid[x+1][y] == 1) count++;
    if (y > 0 && grid[x][y-1] == 1) count++;
    if (y < SIZE-1 && grid[x][y+1] == 1) count++;
    if (count == 1) return 1;
    if (count == 2) return 2;
    return 0;
}

void percolate() {
    int i, j, x, y;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            x = i;
            y = j;
            if (grid[i][j] == 1) {
                grid[i][j] = 2;
                if (check_neighbors(x, y) == 1) {
                    add_cell(x, y);
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (rand() % 2 == 1) {
                add_cell(i, j);
            }
        }
    }
    display_grid();
    percolate();
    display_grid();
    printf("Number of cells: %d\n", num_cells);
    return 0;
}