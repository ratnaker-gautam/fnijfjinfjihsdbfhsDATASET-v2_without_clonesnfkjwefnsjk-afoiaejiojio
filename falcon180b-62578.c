//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define POROSITY 0.7
#define TOTAL_STEPS 1000

enum {
    WALL = 0,
    PATH = 1,
    BLOCKED = 2
};

void init_grid(int grid[][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = WALL;
        }
    }
}

void print_grid(int grid[][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == WALL) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate(int grid[][COLS], int x, int y) {
    int dx, dy;
    for (dx = -1; dx <= 1; dx++) {
        for (dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                if (grid[nx][ny] == BLOCKED) {
                    grid[nx][ny] = PATH;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int grid[ROWS][COLS];
    init_grid(grid);
    int total_blocked = 0;
    int total_percolated = 0;
    int total_steps = 0;
    int x, y;
    while (total_blocked < ROWS * COLS * POROSITY) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (grid[x][y] == WALL) {
            grid[x][y] = BLOCKED;
            total_blocked++;
        }
    }
    while (total_percolated < TOTAL_STEPS) {
        int i, j;
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (grid[i][j] == BLOCKED) {
                    percolate(grid, i, j);
                }
            }
        }
        total_steps++;
        if (total_percolated >= TOTAL_STEPS) {
            break;
        }
    }
    print_grid(grid);
    printf("Total blocked: %d\n", total_blocked);
    printf("Total percolated: %d\n", total_percolated);
    printf("Total steps: %d\n", total_steps);
    return 0;
}