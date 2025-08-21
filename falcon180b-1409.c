//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define P 0.5

int grid[HEIGHT][WIDTH];
int num_filled;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
    num_filled = 0;
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_valid(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return 0;
    }
    return 1;
}

void percolate() {
    int x, y;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                num_filled++;
                if (i > 0 && grid[i-1][j] == 0) {
                    grid[i-1][j] = 1;
                }
                if (i < HEIGHT-1 && grid[i+1][j] == 0) {
                    grid[i+1][j] = 1;
                }
                if (j > 0 && grid[i][j-1] == 0) {
                    grid[i][j-1] = 1;
                }
                if (j < WIDTH-1 && grid[i][j+1] == 0) {
                    grid[i][j+1] = 1;
                }
            }
        }
    }
}

int main() {
    init();
    int x, y;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 100 < P) {
                grid[i][j] = 1;
                num_filled++;
            }
        }
    }
    percolate();
    print_grid();
    printf("Number of filled cells: %d\n", num_filled);
    return 0;
}