//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 21
#define COL 51

int grid[ROW][COL];

void init() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (grid[i][j] == 0) {
                printf(".");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            int neighbors = 0;
            if (i > 0 && grid[i-1][j] == 1) {
                neighbors++;
            }
            if (i < ROW - 1 && grid[i+1][j] == 1) {
                neighbors++;
            }
            if (j > 0 && grid[i][j-1] == 1) {
                neighbors++;
            }
            if (j < COL - 1 && grid[i][j+1] == 1) {
                neighbors++;
            }
            if (neighbors == 3 || neighbors == 2 && grid[i][j] == 1) {
                grid[i][j] = 1;
            } else if (neighbors < 2 || neighbors == 2 && grid[i][j] == 0) {
                grid[i][j] = 0;
            }
        }
    }
}

int main(void) {
    srand(time(NULL));
    init();
    int alive_cells = 0;
    while (alive_cells > 0) {
        print_grid();
        next_generation();
        alive_cells = 0;
        for (int i = 0; i < ROW; i++) {
            for (int j = 0; j < COL; j++) {
                if (grid[i][j] == 1) {
                    alive_cells++;
                }
            }
        }
    }
    return 0;
}