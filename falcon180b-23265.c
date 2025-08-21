//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int grid[SIZE][SIZE];
int num_filled = 0;

void create_grid() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
            if (grid[i][j] == 1) {
                num_filled++;
            }
        }
    }
}

void display_grid() {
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

int check_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }
    if (x < SIZE - 1 && grid[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }
    if (y < SIZE - 1 && grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                int neighbors = check_neighbors(i, j);
                if (neighbors == 1) {
                    grid[i][j] = 1;
                    num_filled++;
                }
            }
        }
    }
}

int main() {
    create_grid();
    display_grid();
    percolate();
    display_grid();
    printf("Number of filled cells: %d\n", num_filled);
    return 0;
}