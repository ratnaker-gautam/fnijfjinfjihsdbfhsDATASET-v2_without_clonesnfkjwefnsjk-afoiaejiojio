//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int grid[SIZE][SIZE];
int num_filled;
int num_visited;

void init_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void visit(int x, int y) {
    int i, j;
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }
    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        num_filled++;
    } else {
        grid[x][y] = 2;
        num_visited++;
    }
    if (x > 0 && grid[x-1][y] == 1) {
        visit(x-1, y);
    }
    if (x < SIZE-1 && grid[x+1][y] == 1) {
        visit(x+1, y);
    }
    if (y > 0 && grid[x][y-1] == 1) {
        visit(x, y-1);
    }
    if (y < SIZE-1 && grid[x][y+1] == 1) {
        visit(x, y+1);
    }
}

void percolate() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                visit(i, j);
            }
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                printf(".");
            } else if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf("O");
            }
        }
        printf("\n");
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    init_grid();
    percolate();
    print_grid();
    printf("Filled: %d\n", num_filled);
    printf("Visited: %d\n", num_visited);
    return 0;
}