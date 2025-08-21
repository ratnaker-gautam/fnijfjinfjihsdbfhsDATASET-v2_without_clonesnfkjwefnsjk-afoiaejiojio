//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3

int grid[ROWS][COLS];
int num_drops;
int connected_components;
int top_row, bottom_row;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void seed_grid() {
    srand(time(NULL));
    for (int i = 0; i < DROPS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        grid[row][col] = 1;
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_connected_components() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1 && (i == 0 || grid[i - 1][j] == 0) &&
                (j == 0 || grid[i][j - 1] == 0)) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    init_grid();
    seed_grid();
    int drops = 0;
    while (connected_components < THRESHOLD) {
        print_grid();
        int x = rand() % ROWS;
        int y = rand() % COLS;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            drops++;
        } else {
            drops = 0;
        }
        if (drops == DROPS) {
            break;
        }
        num_drops++;
    }
    printf("Number of drops: %d\n", num_drops);
    printf("Number of connected components: %d\n", connected_components);
    return 0;
}