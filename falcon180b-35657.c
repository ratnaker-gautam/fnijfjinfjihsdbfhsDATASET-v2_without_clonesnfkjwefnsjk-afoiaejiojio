//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int grid[SIZE][SIZE];
int num_cells = 0;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    grid[0][0] = 1;
    num_cells = 1;
}

void print_grid() {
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

void percolate(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }
    if (grid[x][y] == 1) {
        grid[x][y] = 2;
        num_cells++;
    } else if (grid[x][y] == 0) {
        grid[x][y] = 1;
        num_cells++;
    }
}

void simulate() {
    int x, y;
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < SIZE; j++) {
            x = rand() % SIZE;
            y = rand() % SIZE;
            if (grid[x][y] == 1) {
                percolate(x - 1, y);
                percolate(x + 1, y);
                percolate(x, y - 1);
                percolate(x, y + 1);
            }
        }
    }
}

int main() {
    init_grid();
    simulate();
    print_grid();
    printf("Total cells: %d\n", num_cells);
    return 0;
}