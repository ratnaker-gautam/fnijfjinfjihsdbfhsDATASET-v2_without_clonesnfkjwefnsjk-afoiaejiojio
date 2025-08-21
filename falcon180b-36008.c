//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MAX_DROPS 100

int grid[MAX_ROWS][MAX_COLS];
int num_drops = 0;
int num_connected = 0;

void init_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void draw_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void drop_water() {
    int row = rand() % MAX_ROWS;
    int col = rand() % MAX_COLS;

    if (grid[row][col] == 0) {
        grid[row][col] = 1;
        num_drops++;
    }
}

void check_connections() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i - 1][j] == 0) {
                    grid[i - 1][j] = 1;
                    num_connected++;
                }
                if (i < MAX_ROWS - 1 && grid[i + 1][j] == 0) {
                    grid[i + 1][j] = 1;
                    num_connected++;
                }
                if (j > 0 && grid[i][j - 1] == 0) {
                    grid[i][j - 1] = 1;
                    num_connected++;
                }
                if (j < MAX_COLS - 1 && grid[i][j + 1] == 0) {
                    grid[i][j + 1] = 1;
                    num_connected++;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    for (int i = 0; i < MAX_DROPS; i++) {
        drop_water();
    }

    printf("Grid after %d drops:\n", num_drops);
    draw_grid();

    printf("\nNumber of connected drops: %d\n", num_connected);

    return 0;
}