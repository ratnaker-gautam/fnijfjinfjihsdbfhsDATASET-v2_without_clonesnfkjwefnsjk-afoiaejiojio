//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

#define WALL 0
#define PATH 1

int grid[ROWS][COLS];
int count = 0;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = WALL;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_boundaries(int x, int y) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
        return 0;
    }
    return 1;
}

int check_neighbors(int x, int y) {
    int count = 0;
    if (grid[x - 1][y] == PATH) {
        count++;
    }
    if (grid[x + 1][y] == PATH) {
        count++;
    }
    if (grid[x][y - 1] == PATH) {
        count++;
    }
    if (grid[x][y + 1] == PATH) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    if (grid[x][y] == PATH) {
        grid[x][y] = WALL;
        count--;
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = PATH;
                count++;
            }
        }
    }

    print_grid();

    while (count > 0) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (check_boundaries(x, y) && grid[x][y] == WALL) {
            int neighbors = check_neighbors(x, y);

            if (neighbors == 1) {
                percolate(x, y);
            }
        }
    }

    print_grid();

    return 0;
}