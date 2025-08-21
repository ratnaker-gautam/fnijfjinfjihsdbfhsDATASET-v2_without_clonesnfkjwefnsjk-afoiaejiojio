//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: systematic
/*
 * Game of Life in C
 */

#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 20

int grid[HEIGHT][WIDTH];

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void set_random_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void update_grid() {
    int new_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = 0;

            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH) {
                        neighbors += grid[i + k][j + l];
                    }
                }
            }

            if (neighbors == 3 || (neighbors == 2 && grid[i][j] == 1)) {
                new_grid[i][j] = 1;
            } else {
                new_grid[i][j] = 0;
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    set_random_grid();
    print_grid();

    for (int i = 0; i < 100; i++) {
        update_grid();
        print_grid();
    }

    return 0;
}