//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define POROSITY 0.5

int grid[HEIGHT][WIDTH];
int num_open_sites = 0;

void init_grid() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (rand() % 100 < POROSITY * 100) {
                grid[i][j] = 1;
                num_open_sites++;
            } else {
                grid[i][j] = 0;
            }
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int is_valid_move(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return 0;
    }
    if (grid[x][y] == 1) {
        return 0;
    }
    return 1;
}

void percolate() {
    int i, j;
    int open_neighbors = 0;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                open_neighbors = 0;
                if (is_valid_move(i - 1, j)) {
                    open_neighbors++;
                }
                if (is_valid_move(i + 1, j)) {
                    open_neighbors++;
                }
                if (is_valid_move(i, j - 1)) {
                    open_neighbors++;
                }
                if (is_valid_move(i, j + 1)) {
                    open_neighbors++;
                }
                if (open_neighbors!= 1) {
                    grid[i][j] = 0;
                    num_open_sites--;
                }
            }
        }
    }
}

int main() {
    init_grid();
    print_grid();
    percolate();
    print_grid();
    return 0;
}